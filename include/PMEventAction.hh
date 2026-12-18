#ifndef PMEVENTACTION_HH
#define PMEVENTACTION_HH

#include "G4UserEventAction.hh"
#include "G4Event.hh"
#include "G4ThreeVector.hh"
#include "PMPrimaryGenerator.hh"

class PMRunAction;

class PMEventAction : public G4UserEventAction {
    public:
        PMEventAction();
        virtual ~PMEventAction();

        virtual void BeginOfEventAction(const G4Event*) override;
        virtual void EndOfEventAction(const G4Event*) override;

        void Add_edep(G4double value) {edep += value;};

    private:
        G4double edep = 0.;
};
#endif // PMEVENTACTION_HH
