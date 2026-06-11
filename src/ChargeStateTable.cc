#include "ChargeStateTable.hh"

#include <cmath>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace B2
{

ChargeStateTable::ChargeStateTable(const std::string& tableDirectory)
  : fTableDirectory(tableDirectory)
{
}

void ChargeStateTable::SetTableDirectory(const std::string& tableDirectory)
{
  fTableDirectory = tableDirectory;
  fCache.clear();
}

double ChargeStateTable::GetCrossSection(int projectileZ,
                                         double energyMeVu,
                                         int targetZ,
                                         Medium medium,
                                         int fromDQ,
                                         int toDQ)
{
  const int transitionIndex = GetTransitionIndex(fromDQ, toDQ);
  const Rows& rows = GetRows(projectileZ, medium);
  return Interpolate(rows, energyMeVu, targetZ, transitionIndex);
}

const ChargeStateTable::Rows& ChargeStateTable::GetRows(int projectileZ, Medium medium)
{
  const std::string key = CacheKey(projectileZ, medium);
  auto found = fCache.find(key);
  if (found == fCache.end()) {
    found = fCache.emplace(key, LoadRows(projectileZ, medium)).first;
  }
  return found->second;
}

ChargeStateTable::Rows ChargeStateTable::LoadRows(int projectileZ, Medium medium) const
{
  if (projectileZ < 29 || projectileZ > 94) {
    throw std::out_of_range("Charge-state table supports projectile Z from 29 to 94");
  }

  std::ostringstream path;
  path << fTableDirectory << "/CS_" << projectileZ << "_" << MediumName(medium) << ".txt";

  std::ifstream input(path.str());
  if (!input) {
    throw std::runtime_error("Failed to open charge-state table: " + path.str());
  }

  std::string line;
  std::getline(input, line);  // header

  Rows rows;
  while (std::getline(input, line)) {
    if (line.empty()) {
      continue;
    }

    std::istringstream iss(line);
    int zp = 0;
    Row row;

    iss >> zp >> row.energyMeVu >> row.targetZ;
    if (!iss || zp != projectileZ) {
      throw std::runtime_error("Malformed row in charge-state table: " + path.str());
    }

    for (double& sigma : row.sigma) {
      iss >> sigma;
    }
    if (!iss) {
      throw std::runtime_error("Missing cross-section value in charge-state table: " + path.str());
    }

    rows.push_back(row);
  }

  if (rows.empty()) {
    throw std::runtime_error("Empty charge-state table: " + path.str());
  }

  return rows;
}

double ChargeStateTable::Interpolate(const Rows& rows,
                                     double energyMeVu,
                                     int targetZ,
                                     int transitionIndex) const
{
  if (energyMeVu < 50.0 || energyMeVu > 1000.0) {
    throw std::out_of_range("Charge-state table supports energy from 50 to 1000 MeV/u");
  }
  if (targetZ < 1 || targetZ > 94) {
    throw std::out_of_range("Charge-state table supports target Z from 1 to 94");
  }

  const Row* lower = nullptr;
  const Row* upper = nullptr;

  for (const Row& row : rows) {
    if (row.targetZ != targetZ) {
      continue;
    }

    if (std::fabs(row.energyMeVu - energyMeVu) < 1.0e-9) {
      return row.sigma[transitionIndex];
    }

    if (row.energyMeVu < energyMeVu &&
        (lower == nullptr || row.energyMeVu > lower->energyMeVu)) {
      lower = &row;
    }

    if (row.energyMeVu > energyMeVu &&
        (upper == nullptr || row.energyMeVu < upper->energyMeVu)) {
      upper = &row;
    }
  }

  if (lower == nullptr || upper == nullptr) {
    throw std::runtime_error("Could not bracket requested energy in charge-state table");
  }

  const double weight = (energyMeVu - lower->energyMeVu) /
                        (upper->energyMeVu - lower->energyMeVu);
  return lower->sigma[transitionIndex] * (1.0 - weight) +
         upper->sigma[transitionIndex] * weight;
}

int ChargeStateTable::GetTransitionIndex(int fromDQ, int toDQ)
{
  if (fromDQ < 0 || fromDQ > 6 || toDQ < 0 || toDQ > 6 ||
      std::abs(fromDQ - toDQ) != 1) {
    throw std::out_of_range("Only adjacent dQ transitions in the range 0..6 are supported");
  }

  if (toDQ == fromDQ + 1) {
    return 2 * fromDQ;
  }
  return 2 * toDQ + 1;
}

std::string ChargeStateTable::MediumName(Medium medium)
{
  return medium == Medium::Gas ? "gas" : "solid";
}

std::string ChargeStateTable::CacheKey(int projectileZ, Medium medium)
{
  std::ostringstream key;
  key << projectileZ << "_" << MediumName(medium);
  return key.str();
}

}  // namespace B2
