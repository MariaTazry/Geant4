#include "run.hh"

#if __has_include("G4AnalysisManager.hh")
#include "G4AnalysisManager.hh"
#else
#include "g4root.hh"
#endif

#include <sstream>

MyRunAction::MyRunAction()
{
    G4AnalysisManager* man =
        G4AnalysisManager::Instance();

    man->CreateNtuple("Hits", "Hits");

    man->CreateNtupleIColumn("fEvent");
    man->CreateNtupleDColumn("fX");
    man->CreateNtupleDColumn("fY");
    man->CreateNtupleDColumn("fZ");

    man->FinishNtuple(0);
}

MyRunAction::~MyRunAction()
{}

void MyRunAction::BeginOfRunAction(const G4Run* run)
{
    G4AnalysisManager* man =
        G4AnalysisManager::Instance();

    G4int runID = run->GetRunID();

    std::stringstream strRunID;
    strRunID << runID;

    man->OpenFile(
        "output" + strRunID.str() + ".root");
}

void MyRunAction::EndOfRunAction(const G4Run*)
{
    G4AnalysisManager* man =
        G4AnalysisManager::Instance();

    man->Write();
    man->CloseFile();
}