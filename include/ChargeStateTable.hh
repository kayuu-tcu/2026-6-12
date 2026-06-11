#ifndef B2ChargeStateTable_h
#define B2ChargeStateTable_h 1

#include <map>
#include <string>
#include <vector>

namespace B2
{

class ChargeStateTable
{
  public:
    enum class Medium
    {
      Gas,
      Solid
    };

    explicit ChargeStateTable(const std::string& tableDirectory = "data/ChargeStates");

    double GetCrossSection(int projectileZ,
                           double energyMeVu,
                           int targetZ,
                           Medium medium,
                           int fromDQ,
                           int toDQ);

    const std::string& GetTableDirectory() const { return fTableDirectory; }
    void SetTableDirectory(const std::string& tableDirectory);

  private:
    struct Row
    {
      int targetZ = 0;
      double energyMeVu = 0.0;
      double sigma[12] = {};
    };

    using Rows = std::vector<Row>;

    const Rows& GetRows(int projectileZ, Medium medium);
    Rows LoadRows(int projectileZ, Medium medium) const;
    double Interpolate(const Rows& rows,
                       double energyMeVu,
                       int targetZ,
                       int transitionIndex) const;

    static int GetTransitionIndex(int fromDQ, int toDQ);
    static std::string MediumName(Medium medium);
    static std::string CacheKey(int projectileZ, Medium medium);

    std::string fTableDirectory;
    std::map<std::string, Rows> fCache;
};

}  // namespace B2

#endif
