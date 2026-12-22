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

#include "Configure.hh"

class PMPrimaryGenerator : public G4VUserPrimaryGeneratorAction {
    private:
        G4ParticleGun *fParticleGun;
        const particle_cfg& fParticle_cfg;
    public:
        // Construcor
        PMPrimaryGenerator(const particle_cfg& particle);
        // Destructor
        ~PMPrimaryGenerator();

        // Main method of the class
        virtual void GeneratePrimaries(G4Event *);


};

#endif
