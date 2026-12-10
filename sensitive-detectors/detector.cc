#include "detector.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4StepPoint.hh"
#include "G4VTouchable.hh"
#include "G4VPhysicalVolume.hh"
#include "G4OpticalPhoton.hh"
#include "G4SystemOfUnits.hh"
#include "G4ios.hh"

MySensitiveDetector::MySensitiveDetector(G4String name)
    : G4VSensitiveDetector(name)
{
}

MySensitiveDetector::~MySensitiveDetector()
{
}

G4bool MySensitiveDetector::ProcessHits(
    G4Step *aStep,
    G4TouchableHistory *
)
{
    G4Track *track = aStep->GetTrack();

    if (track->GetDefinition() !=
        G4OpticalPhoton::OpticalPhotonDefinition())
    {
        return false;
    }

    G4StepPoint *preStepPoint =
        aStep->GetPreStepPoint();

    G4ThreeVector posPhoton =
        preStepPoint->GetPosition();

    const G4VTouchable *touchable =
        preStepPoint->GetTouchable();

    G4int copyNo =
        touchable->GetCopyNumber();

    G4VPhysicalVolume *physVol =
        touchable->GetVolume();

    G4ThreeVector posDetector =
        physVol->GetTranslation();

    G4cout << "Photon position (mm): "
           << posPhoton/mm << G4endl;

    G4cout << "Copy number: "
           << copyNo << G4endl;

    G4cout << "Detector position (mm): "
           << posDetector/mm << G4endl;

    track->SetTrackStatus(fStopAndKill);

    return true;
}