#ifndef PMRUNACTION_HH
#define PMRUNACTION_HH

#include "G4UserRunAction.hh"
#include "G4Accumulable.hh"

#include "G4Run.hh"

#include "G4AnalysisManager.hh"

#include "G4SystemOfUnits.hh"

#include "G4UnitsTable.hh"

#include "Configure.hh"

struct photon_stats {
    G4int photons = 0;

    G4int exit_top = 0;
    G4int exit_bot = 0;

    G4int exit_Xplus = 0;
    G4int exit_Xminus = 0;
    G4int exit_Yplus = 0;
    G4int exit_Yminus = 0;

    G4int killed_max_bounces = 0;
    G4int absorbed = 0;

    G4int exit_other = 0;
};

class PMRunAction : public G4UserRunAction {
    private:
        const config_cfg& fConfig_cfg;

        G4Accumulable<G4int> fPhotons = 0;

        G4Accumulable<G4int> fExit_top = 0;
        G4Accumulable<G4int> fExit_bot = 0;

        G4Accumulable<G4int> fExit_Xplus = 0;
        G4Accumulable<G4int> fExit_Xminus = 0;
        G4Accumulable<G4int> fExit_Yplus = 0;
        G4Accumulable<G4int> fExit_Yminus = 0;

        G4Accumulable<G4int> fKilled_max_bounces = 0;
        G4Accumulable<G4int> fAbsorbed = 0;

        G4Accumulable<G4int> fExitOther = 0;


    public:
        PMRunAction(const config_cfg& cfg);
        ~PMRunAction();

        virtual void BeginOfRunAction(const G4Run* );
        virtual void EndOfRunAction(const G4Run* );

        void Add_event(const photon_stats& stats);
};

#endif
