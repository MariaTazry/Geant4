#include "run.hh"

MyRunAction::MyRunAction()
{
    G4AnalysisManager *man =
        G4AnalysisManager::Instance();

    man->SetVerboseLevel(1);

    man->CreateNtuple("Hits", "Hits");

    man->CreateNtupleIColumn("fEvent");
    man->CreateNtupleDColumn("fX");
    man->CreateNtupleDColumn("fY");
    man->CreateNtupleDColumn("fZ");

    man->FinishNtuple();
}

MyRunAction::~MyRunAction()
{}

void MyRunAction::BeginOfRunAction(const G4Run*)
{
    G4AnalysisManager *man =
        G4AnalysisManager::Instance();

    man->OpenFile("output.root");
}

void MyRunAction::EndOfRunAction(const G4Run*)
{
    G4AnalysisManager *man =
        G4AnalysisManager::Instance();

    man->Write();
    man->CloseFile();
}