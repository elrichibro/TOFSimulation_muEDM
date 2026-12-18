#include "PMEventAction.hh"

#include "G4RunManager.hh"
#include "G4AnalysisManager.hh"
#include "PMPrimaryGenerator.hh"
#include "G4SystemOfUnits.hh"
#include "G4Run.hh"


PMEventAction::PMEventAction() {}

PMEventAction::~PMEventAction() {}

void PMEventAction::BeginOfEventAction(const G4Event*) {
    edep = 0.;
}

void PMEventAction::EndOfEventAction(const G4Event*) {
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    analysisManager->FillH1(0, edep);
}
