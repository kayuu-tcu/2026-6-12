//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
//
/// \file B2/B2a/src/PrimaryGeneratorAction.cc
/// \brief Implementation of the B2::PrimaryGeneratorAction class

#include "PrimaryGeneratorAction.hh"
#include "G4IonTable.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"
#include "G4ParticleDefinition.hh"
namespace B2
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

PrimaryGeneratorAction::PrimaryGeneratorAction()
{
  G4int nofParticles = 1;
  fParticleGun = new G4ParticleGun(nofParticles);

  // default particle kinematic



}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
  delete fParticleGun;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event)
{
  // This function is called at the begining of event

  // In order to avoid dependence of PrimaryGeneratorAction
  // on DetectorConstruction class we get world volume
  // from G4LogicalVolumeStore.
G4double excitEnergy = 0.0 * keV;
fIons.push_back(G4IonTable::GetIonTable()->GetIon(20, 40, excitEnergy)); // Ca-40
fIons.push_back(G4IonTable::GetIonTable()->GetIon(21, 45, excitEnergy)); // Sc-45
fIons.push_back(G4IonTable::GetIonTable()->GetIon(22, 48, excitEnergy)); // Ti-48
fIons.push_back(G4IonTable::GetIonTable()->GetIon(23, 51, excitEnergy)); // V-51
fIons.push_back(G4IonTable::GetIonTable()->GetIon(24, 52, excitEnergy)); // Cr-52
 fIons.push_back(G4IonTable::GetIonTable()->GetIon(25, 55, excitEnergy)); // Mn-55
//  fIons.push_back(G4IonTable::GetIonTable()->GetIon(25, 52, excitEnergy));
//  fIons.push_back(G4IonTable::GetIonTable()->GetIon(25, 53, excitEnergy));
//  fIons.push_back(G4IonTable::GetIonTable()->GetIon(25, 54, excitEnergy));
 //  fIons.push_back(G4IonTable::GetIonTable()->GetIon(25, 56, excitEnergy));
 fIons.push_back(G4IonTable::GetIonTable()->GetIon(26, 56, excitEnergy)); // Fe-56
//  fIons.push_back(G4IonTable::GetIonTable()->GetIon(26, 53, excitEnergy));
//  fIons.push_back(G4IonTable::GetIonTable()->GetIon(26, 54, excitEnergy));
//  fIons.push_back(G4IonTable::GetIonTable()->GetIon(26, 55, excitEnergy));
//  fIons.push_back(G4IonTable::GetIonTable()->GetIon(26, 57, excitEnergy));
  fIons.push_back(G4IonTable::GetIonTable()->GetIon(27, 59, excitEnergy)); // Co-59
 fIons.push_back(G4IonTable::GetIonTable()->GetIon(28, 58, excitEnergy)); // Ni-58
 fIons.push_back(G4IonTable::GetIonTable()->GetIon(29, 63, excitEnergy)); // Cu-63
 fIons.push_back(G4IonTable::GetIonTable()->GetIon(30, 64, excitEnergy)); // Zn-64
fIons.push_back(G4IonTable::GetIonTable()->GetIon(31, 69, excitEnergy)); // Ga-69
fIons.push_back(G4IonTable::GetIonTable()->GetIon(32, 74, excitEnergy)); // Ge-74
fIons.push_back(G4IonTable::GetIonTable()->GetIon(33, 75, excitEnergy)); // As-75
fIons.push_back(G4IonTable::GetIonTable()->GetIon(34, 80, excitEnergy)); // Se-80
fIons.push_back(G4IonTable::GetIonTable()->GetIon(35, 79, excitEnergy)); // Br-79
fIons.push_back(G4IonTable::GetIonTable()->GetIon(36, 84, excitEnergy)); // Kr-84
fIons.push_back(G4IonTable::GetIonTable()->GetIon(37, 85, excitEnergy)); // Rb-85
fIons.push_back(G4IonTable::GetIonTable()->GetIon(38, 88, excitEnergy)); // Sr-88
fIons.push_back(G4IonTable::GetIonTable()->GetIon(39, 89, excitEnergy)); // Y-89
fIons.push_back(G4IonTable::GetIonTable()->GetIon(40, 90, excitEnergy)); // Zr-90
fIons.push_back(G4IonTable::GetIonTable()->GetIon(41, 93, excitEnergy)); // Nb-93
fIons.push_back(G4IonTable::GetIonTable()->GetIon(42, 98, excitEnergy)); // Mo-98
fIons.push_back(G4IonTable::GetIonTable()->GetIon(43, 99, excitEnergy)); // Tc-99（常用放射性核）
fIons.push_back(G4IonTable::GetIonTable()->GetIon(44, 102, excitEnergy)); // Ru-102
fIons.push_back(G4IonTable::GetIonTable()->GetIon(45, 103, excitEnergy)); // Rh-103
fIons.push_back(G4IonTable::GetIonTable()->GetIon(46, 106, excitEnergy)); // Pd-106
fIons.push_back(G4IonTable::GetIonTable()->GetIon(47, 107, excitEnergy)); // Ag-107
fIons.push_back(G4IonTable::GetIonTable()->GetIon(48, 114, excitEnergy)); // Cd-114
fIons.push_back(G4IonTable::GetIonTable()->GetIon(49, 115, excitEnergy)); // In-115
fIons.push_back(G4IonTable::GetIonTable()->GetIon(50, 120, excitEnergy)); // Sn-120
fIons.push_back(G4IonTable::GetIonTable()->GetIon(51, 121, excitEnergy)); // Sb-121
fIons.push_back(G4IonTable::GetIonTable()->GetIon(52, 130, excitEnergy)); // Te-130
fIons.push_back(G4IonTable::GetIonTable()->GetIon(53, 127, excitEnergy)); // I-127
fIons.push_back(G4IonTable::GetIonTable()->GetIon(54, 132, excitEnergy)); // Xe-132
fIons.push_back(G4IonTable::GetIonTable()->GetIon(55, 133, excitEnergy)); // Cs-133
fIons.push_back(G4IonTable::GetIonTable()->GetIon(56, 138, excitEnergy)); // Ba-138
fIons.push_back(G4IonTable::GetIonTable()->GetIon(57, 139, excitEnergy)); // La-139
fIons.push_back(G4IonTable::GetIonTable()->GetIon(58, 140, excitEnergy)); // Ce-140
fIons.push_back(G4IonTable::GetIonTable()->GetIon(59, 141, excitEnergy)); // Pr-141
 fIons.push_back(G4IonTable::GetIonTable()->GetIon(60, 142, excitEnergy)); // Nd-142
  for (auto ion : fIons) {
      if (!ion) {
        G4Exception("GeneratePrimaries()", "IonNull",
                    FatalException, "Ion is nullptr!");
      }
    }
  

G4int idx = G4RandFlat::shootInt(fIons.size());
  G4ParticleDefinition* ion = fIons[idx];

  fParticleGun->SetParticleDefinition(ion);
  //  fParticleGun->SetParticleCharge(ion->GetPDGCharge());



  G4int A = ion->GetBaryonNumber();
  G4int Z = ion->GetAtomicNumber();
  fParticleGun->SetParticleCharge(Z * eplus);
  G4double energy = A * 260.0 * MeV;
  fParticleGun->SetParticleEnergy(energy);

fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));

  G4double worldZHalfLength = 0;
  G4LogicalVolume* worldLV = G4LogicalVolumeStore::GetInstance()->GetVolume("World");
  G4Box* worldBox = nullptr;
  if (worldLV) worldBox = dynamic_cast<G4Box*>(worldLV->GetSolid());
  if (worldBox)
    worldZHalfLength = worldBox->GetZHalfLength();
  else {
    G4cerr << "World volume of box not found." << G4endl;
    G4cerr << "Perhaps you have changed geometry." << G4endl;
    G4cerr << "The gun will be place in the center." << G4endl;
  }

  G4double icZHalfLength = 0.0;
    G4LogicalVolume* icLV = G4LogicalVolumeStore::GetInstance()->GetVolume("logicIC");
    G4Box* icBox = nullptr;
    if (icLV) icBox = dynamic_cast<G4Box*>(icLV->GetSolid());
    if (icBox) {
        icZHalfLength = icBox->GetZHalfLength();
    } else {
        G4cerr << "IC volume of box not found. Using default position." << G4endl;
        
    }


  // Starting a primary particle close to the world boundary.
  //
  fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., -icZHalfLength + 1 * um));

  fParticleGun->GeneratePrimaryVertex(event);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}  // namespace B2
