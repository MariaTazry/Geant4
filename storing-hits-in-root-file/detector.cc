#include "detector.hh"

MySensitiveDetector::MySensitiveDetector(G4String name)
    : G4VSensitiveDetector(name)
{}

MySensitiveDetector::~MySensitiveDetector()
{}

G4bool MySensitiveDetector::ProcessHits(
    G4Step *aStep,
    G4TouchableHistory *)
{
    G4Track *track = aStep->GetTrack();

    track->SetTrackStatus(fStopAndKill);

    G4StepPoint *preStepPoint =
        aStep->GetPreStepPoint();

    const G4VTouchable *touchable =
        preStepPoint->GetTouchable();

    G4VPhysicalVolume *physVol =
        touchable->GetVolume();

    G4ThreeVector posDetector =
        physVol->GetTranslation();

    G4cout << "Detector position: "
           << posDetector << G4endl;

    G4int evt = G4RunManager::GetRunManager()
        ->GetCurrentEvent()->GetEventID();

    G4AnalysisManager *man =
        G4AnalysisManager::Instance();

    man->FillNtupleIColumn(0, evt);

    man->FillNtupleDColumn(
        1, posDetector.x()/mm);

    man->FillNtupleDColumn(
        2, posDetector.y()/mm);

    man->FillNtupleDColumn(
        3, posDetector.z()/mm);

    man->AddNtupleRow();

    return true;
}