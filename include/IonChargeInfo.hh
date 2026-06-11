#ifndef B2IonChargeInfo_h
#define B2IonChargeInfo_h 1

#include "G4ThreeVector.hh"
#include "G4VUserTrackInformation.hh"
#include "globals.hh"

namespace B2
{

class IonChargeInfo : public G4VUserTrackInformation
{
  public:
    IonChargeInfo(G4int initialQ = 0, G4int initialDQ = 0);
    ~IonChargeInfo() override = default;

    G4int GetInitialQ() const { return fInitialQ; }
    G4int GetCurrentQ() const { return fCurrentQ; }
    G4int GetCurrentDQ() const { return fCurrentDQ; }
    G4int GetNChargeChanges() const { return fNChargeChanges; }
    G4ThreeVector GetLastChangePosition() const { return fLastChangePosition; }

    void SetCurrentQ(G4int q);
    void SetCurrentDQ(G4int dQ);
    void RecordChargeChange(G4int newQ, G4int newDQ, const G4ThreeVector& position);

    void Print() const override;

  private:
    G4int fInitialQ = 0;
    G4int fCurrentQ = 0;
    G4int fCurrentDQ = 0;
    G4int fNChargeChanges = 0;
    G4ThreeVector fLastChangePosition;
};

}  // namespace B2

#endif
