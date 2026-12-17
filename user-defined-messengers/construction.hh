#ifndef CONSTRUCTION_HH
#define CONSTRUCTION_HH

#include "G4VUserDetectorConstruction.hh"
#include "G4VPhysicalVolume.hh"
#include "G4LogicalVolume.hh"
#include "G4Box.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4GenericMessenger.hh"
#include "G4Material.hh"
#include "G4Element.hh"

#include "detector.hh"

class MyDetectorConstruction
    : public G4VUserDetectorConstruction
{
public:
    MyDetectorConstruction();
    ~MyDetectorConstruction() override;

    G4VPhysicalVolume* Construct() override;

private:
    void ConstructSDandField() override;
    void DefineMaterials();

    G4int nCols;
    G4int nRows;

    G4GenericMessenger* fMessenger;

    G4Material* Aerogel;
    G4Material* worldMat;

    G4LogicalVolume* logicDetector;
};

#endif