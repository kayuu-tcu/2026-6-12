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
/// \file B2/B2a/include/DetectorConstruction.hh
/// \brief Definition of the B2a::DetectorConstruction class

#ifndef B2aDetectorConstruction_h
#define B2aDetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"
#include "G4Threading.hh"
#include "globals.hh"

class G4VPhysicalVolume;
class G4LogicalVolume;
class G4Material;
class G4UserLimits;
class G4GlobalMagFieldMessenger;

namespace B2a
{

class DetectorMessenger;

/// Detector construction class to define materials, geometry
/// and global uniform magnetic field.

class DetectorConstruction : public G4VUserDetectorConstruction
{
  public:
    DetectorConstruction();
    ~DetectorConstruction() override;
    G4int GetNbOfSegments() const { return fNbOfSegments; }
    G4LogicalVolume* GetLogicSegment(G4int i) const { return fLogicSegment[i]; }

    static G4ThreadLocal G4GlobalMagFieldMessenger* fMagFieldMessenger;
  public:
    G4VPhysicalVolume* Construct() override;
    void ConstructSDandField() override;
  public:
  void DefineMaterials();
  G4VPhysicalVolume* DefineVolumes();
    // Set methods
void SetICMaterial(G4String materialName);
  void SetCylinderMaterial(G4String materialName);
  void SetMaxStep(G4double maxStep);
  void SetCheckOverlaps(G4bool checkOverlaps);


  private:
  G4String fDetectorName;

    // methods
G4LogicalVolume* GetScoringVolume() const { return fScoringVolume; }
  G4LogicalVolume* GetICVolume() const { return fLogicIC; }
  G4LogicalVolume* GetCylinderVolume() const { return fLogicCylinder; }
G4String* fSegmentSDNames; 

  G4double fICsizeX;
  G4double fICsizeY;
  G4double fICsizeZ;
  G4double fCylRadius;
  G4double fCylLength;
  G4double fElectrodeX;
  G4double fElectrodeY;
  G4double fElectrodeZ;
  G4double pressure;

// volumes
  G4LogicalVolume* fLogicIC;
  G4LogicalVolume* fLogicCylinder;
  G4LogicalVolume* fScoringVolume;
  G4int fNbOfSegments;                 // 分段数量
  G4LogicalVolume** fLogicSegment;     // 分段逻辑卷数组
  G4double fSegmentLength;             // 每段长度
  G4double fSegmentSpacing;            // 每段间距

  // materials
  G4Material* fICMaterial;
  G4Material* fCylinderMaterial;
  
  // other members
  G4UserLimits* fStepLimit;
  DetectorMessenger* fMessenger;
  G4bool fCheckOverlaps;
};

}  // namespace B2a

#endif
