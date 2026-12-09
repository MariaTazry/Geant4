#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4VisManager.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

#include "construction.hh"
#include "physics.hh"

int main(int argc, char** argv)
{
    G4RunManager* runManager = new G4RunManager();

    runManager->SetUserInitialization(
        new MyDetectorConstruction()
    );

    runManager->SetUserInitialization(
        new MyPhysicsList()
    );

    runManager->Initialize();

    G4UIExecutive* ui = new G4UIExecutive(argc, argv);

    G4VisManager* visManager = new G4VisExecutive();
    visManager->Initialize();

    G4UImanager* UIManager = G4UImanager::GetUIpointer();

    UIManager->ApplyCommand("/vis/open TSG");

    UIManager->ApplyCommand("/vis/drawVolume");

    UIManager->ApplyCommand(
        "/vis/geometry/set/visibility logicWorld 0 true"
    );

    UIManager->ApplyCommand(
        "/vis/viewer/set/style wireframe"
    );

    UIManager->ApplyCommand(
        "/vis/viewer/set/viewpointVector 1 1 1"
    );

    UIManager->ApplyCommand("/vis/viewer/refresh");

    // Export the geometry directly as a PNG image
    UIManager->ApplyCommand(
        "/vis/tsg/export zb_png world-geometry.png"
    );

    ui->SessionStart();

    delete ui;
    delete visManager;
    delete runManager;

    return 0;
}