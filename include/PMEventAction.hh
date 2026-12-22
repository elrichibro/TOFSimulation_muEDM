#ifndef PMEVENTACTION_HH
#define PMEVENTACTION_HH

#include "G4UserEventAction.hh"
#include "G4Event.hh"
#include "G4ThreeVector.hh"
#include "PMPrimaryGenerator.hh"

#include "PMRunAction.hh"

class PMEventAction : public G4UserEventAction {
    private:
        G4double edep = 0.;

        photon_stats fStats;
        
        PMRunAction* fRun_action = nullptr;
        
    public:
        PMEventAction(PMRunAction* runAction);
        virtual ~PMEventAction();

        virtual void BeginOfEventAction(const G4Event*) override;
        virtual void EndOfEventAction(const G4Event*) override;

        void Add_edep(G4double value) {edep += value;};
        
        photon_stats& Get_stats() {return fStats;};
};
#endif // PMEVENTACTION_HH
