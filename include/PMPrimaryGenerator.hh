#ifndef PMPRIMARYGENERATOR_HH
#define PMPRIMARYGENERATOR_HH

// Mother class G4VUserPrimaryGeneratorAction for the our custom class: PMPrimaryGenerator  
#include "G4VUserPrimaryGeneratorAction.hh"

#include "G4ParticleDefinition.hh"
#include "G4ParticleGun.hh"

// Take particles from this
#include "G4ParticleTable.hh"

// Usefull for units
#include "G4SystemOfUnits.hh"

class PMPrimaryGenerator : public G4VUserPrimaryGeneratorAction {
    public:
        // Construcor
        PMPrimaryGenerator();
        // Destructor
        ~PMPrimaryGenerator();

        // Main method of the class
        virtual void GeneratePrimaries(G4Event *);

    private:
        G4ParticleGun *fParticleGun;
};

#endif
