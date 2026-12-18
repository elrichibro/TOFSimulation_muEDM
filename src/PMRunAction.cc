#include "PMRunAction.hh"
#include "G4RunManager.hh"
#include "Randomize.hh"
//#include <ctime>
//#include <random>

PMRunAction::PMRunAction() {
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    analysisManager->CreateH2("h_hits_top_surface", "Histogram hits (x, y) Z top", 200, -1.0*cm, 1.0*cm, 200, -1.0*cm, 1.0*cm);
    analysisManager->CreateH2("h_hits_bot_surface", "Histogram hits (x, y) Z bottom", 200, -1.0*cm, 1.0*cm, 200, -1.0*cm, 1.0*cm);

    analysisManager->CreateH2("h_hits_exit_top", "Histogram exit_hits (x, y) Z top", 200, -1.0*cm, 1.0*cm, 200, -1.0*cm, 1.0*cm);
    analysisManager->CreateH2("h_hits_exit_bot", "Histogram exit_hits (x, y) Z bottom", 200, -1.0*cm, 1.0*cm, 200, -1.0*cm, 1.0*cm);

    analysisManager->CreateH1("h_edep", "Histogram deposited energy", 200, 0, 100*keV);
    analysisManager->CreateH1("h_reflexions", "Histogram reflexions number", 500, 0, 500);
}

PMRunAction::~PMRunAction() {}

void PMRunAction::BeginOfRunAction(const G4Run *run) {
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    G4int runID = run->GetRunID();
    //G4long seed = time(NULL) + runID; // oppure una combinazione che garantisca unicit�
    //G4Random::setTheSeed(seed);
    //G4cout << "Inizio run " << runID << " con seme " << seed << G4endl;

    std::stringstream strRunID;
    strRunID << runID;

    analysisManager->OpenFile("output" + strRunID.str() + ".root");
    //analysisManager->OpenFile("output.root");
}

void PMRunAction::EndOfRunAction(const G4Run *run) {
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    analysisManager->Write();

    analysisManager->CloseFile();
}
