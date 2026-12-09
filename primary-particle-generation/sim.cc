#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4VisManager.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

#include "construction.hh"
#include "physics.hh"
#include "action.hh"

int main(int argc, char** argv)
{
    G4RunManager* runManager = new G4RunManager();

    runManager->SetUserInitialization(
        new MyDetectorConstruction()
    );

    runManager->SetUserInitialization(
        new MyPhysicsList()
    );

    runManager->SetUserInitialization(
        new MyActionInitialization()
    );

    runManager->Initialize();

    G4UIExecutive* ui = new G4UIExecutive(argc, argv);

    G4VisManager* visManager = new G4VisExecutive();
    visManager->Initialize();

    G4UImanager* UIManager = G4UImanager::GetUIpointer();

    // Geometry visualization
    UIManager->ApplyCommand("/vis/open TSG");
    UIManager->ApplyCommand("/vis/drawVolume");

    UIManager->ApplyCommand(
        "/vis/geometry/set/visibility logicWorld 0 true"
    );

    UIManager->ApplyCommand(
        "/vis/viewer/set/style wireframe"
    );

    UIManager->ApplyCommand(
        "/vis/viewer/set/viewpointVector 1 2 3"
    );

    UIManager->ApplyCommand(
        "/vis/viewer/set/autoRefresh true"
    );

    // Particle trajectory visualization
    UIManager->ApplyCommand(
        "/vis/scene/add/trajectories smooth"
    );

    UIManager->ApplyCommand(
        "/vis/modeling/trajectories/create/drawByParticleID"
    );

    UIManager->ApplyCommand(
        "/vis/modeling/trajectories/drawByParticleID-0/set proton yellow"
    );

    UIManager->ApplyCommand(
        "/vis/scene/endOfEventAction accumulate 10"
    );

    // Generate and transport one proton
    UIManager->ApplyCommand("/run/verbose 1");
    UIManager->ApplyCommand("/run/beamOn 1");

    UIManager->ApplyCommand("/vis/viewer/rebuild");
    UIManager->ApplyCommand("/vis/viewer/flush");

    // Automatically export the particle trajectory
    UIManager->ApplyCommand(
        "/vis/tsg/export zb_png proton-trajectory.png"
    );

    ui->SessionStart();

    delete ui;
    delete visManager;
    delete runManager;

    return 0;
}