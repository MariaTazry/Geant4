#include "construction.hh"

#include "G4MaterialPropertiesTable.hh"
#include "G4SDManager.hh"
#include "G4ApplicationState.hh"

MyDetectorConstruction::MyDetectorConstruction()
{
    nCols = 100;
    nRows = 100;

    fMessenger = new G4GenericMessenger(
        this, "/detector/", "Detector Construction");

    fMessenger->DeclareProperty(
        "nCols", nCols, "Number of columns")
        .SetParameterName("value", false)
        .SetRange("value>=1 && value<=100")
        .SetStates(G4State_PreInit, G4State_Idle);

    fMessenger->DeclareProperty(
        "nRows", nRows, "Number of rows")
        .SetParameterName("value", false)
        .SetRange("value>=1 && value<=100")
        .SetStates(G4State_PreInit, G4State_Idle);

    DefineMaterials();
}

MyDetectorConstruction::~MyDetectorConstruction()
{
    delete fMessenger;
}

void MyDetectorConstruction::DefineMaterials()
{
    G4NistManager* nist = G4NistManager::Instance();

    G4Material* SiO2 =
        new G4Material("SiO2", 2.201*g/cm3, 2);

    SiO2->AddElement(nist->FindOrBuildElement("Si"), 1);
    SiO2->AddElement(nist->FindOrBuildElement("O"), 2);

    G4Material* H2O =
        new G4Material("H2O", 1.000*g/cm3, 2);

    H2O->AddElement(nist->FindOrBuildElement("H"), 2);
    H2O->AddElement(nist->FindOrBuildElement("O"), 1);

    G4Element* C = nist->FindOrBuildElement("C");

    Aerogel = new G4Material(
        "Aerogel", 0.200*g/cm3, 3);

    Aerogel->AddMaterial(SiO2, 62.5*perCent);
    Aerogel->AddMaterial(H2O, 37.4*perCent);
    Aerogel->AddElement(C, 0.1*perCent);

    worldMat = nist->FindOrBuildMaterial("G4_AIR");

    G4double energy[2] = {
        1.239841939*eV/0.9,
        1.239841939*eV/0.2
    };

    G4double rindexAerogel[2] = {1.1, 1.1};
    G4double rindexWorld[2] = {1.0, 1.0};

    G4MaterialPropertiesTable* mptAerogel =
        new G4MaterialPropertiesTable();

    mptAerogel->AddProperty(
        "RINDEX", energy, rindexAerogel, 2);

    Aerogel->SetMaterialPropertiesTable(mptAerogel);

    G4MaterialPropertiesTable* mptWorld =
        new G4MaterialPropertiesTable();

    mptWorld->AddProperty(
        "RINDEX", energy, rindexWorld, 2);

    worldMat->SetMaterialPropertiesTable(mptWorld);
}

G4VPhysicalVolume* MyDetectorConstruction::Construct()
{
    G4double xWorld = 0.5*m;
    G4double yWorld = 0.5*m;
    G4double zWorld = 0.5*m;

    G4Box* solidWorld = new G4Box(
        "solidWorld", xWorld, yWorld, zWorld);

    G4LogicalVolume* logicWorld = new G4LogicalVolume(
        solidWorld, worldMat, "logicWorld");

    G4VPhysicalVolume* physWorld = new G4PVPlacement(
        0,
        G4ThreeVector(0., 0., 0.),
        logicWorld,
        "physWorld",
        0,
        false,
        0,
        true);

    G4Box* solidRadiator = new G4Box(
        "solidRadiator", 0.4*m, 0.4*m, 0.01*m);

    G4LogicalVolume* logicRadiator = new G4LogicalVolume(
        solidRadiator, Aerogel, "logicRadiator");

    new G4PVPlacement(
        0,
        G4ThreeVector(0., 0., 0.25*m),
        logicRadiator,
        "physRadiator",
        logicWorld,
        false,
        0,
        true);

    G4double halfX = xWorld/nRows;
    G4double halfY = yWorld/nCols;

    G4Box* solidDetector = new G4Box(
        "solidDetector", halfX, halfY, 0.01*m);

    logicDetector = new G4LogicalVolume(
        solidDetector, worldMat, "logicDetector");

    for(G4int i = 0; i < nRows; i++)
    {
        for(G4int j = 0; j < nCols; j++)
        {
            G4double x =
                -xWorld + (i + 0.5)*2*halfX;

            G4double y =
                -yWorld + (j + 0.5)*2*halfY;

            new G4PVPlacement(
                0,
                G4ThreeVector(x, y, 0.49*m),
                logicDetector,
                "physDetector",
                logicWorld,
                false,
                j + i*nCols,
                false);
        }
    }

    G4cout << "Detector configuration: "
           << nRows << " rows x "
           << nCols << " columns" << G4endl;

    G4cout << "Total detector cells: "
           << nRows*nCols << G4endl;

    return physWorld;
}

void MyDetectorConstruction::ConstructSDandField()
{
    G4SDManager* sdManager =
        G4SDManager::GetSDMpointer();

    G4VSensitiveDetector* sensDet =
        sdManager->FindSensitiveDetector(
            "SensitiveDetector", false);

    if(!sensDet)
    {
        sensDet = new MySensitiveDetector(
            "SensitiveDetector");

        sdManager->AddNewDetector(sensDet);
    }

    logicDetector->SetSensitiveDetector(sensDet);
}