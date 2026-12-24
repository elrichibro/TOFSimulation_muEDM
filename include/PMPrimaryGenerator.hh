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

        G4ThreeVector fPosition;
        G4double fSigma_x;
        G4double fSigma_y;

        G4double fMomentum;
        G4double fSigma_mom;

        G4ThreeVector fDirection;
        G4double fSigma_theta;
    public:
        // Construcor
        PMPrimaryGenerator(const particle_cfg& particle);
        // Destructor
        ~PMPrimaryGenerator();

        // Main method of the class
        virtual void GeneratePrimaries(G4Event *);

};

#endif
