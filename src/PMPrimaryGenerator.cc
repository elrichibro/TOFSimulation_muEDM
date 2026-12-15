// Header file for the class PMPrimaryGenerator 
#include "PMPrimaryGenerator.hh"

// Geant4 Class
#include "G4PhysicalConstants.hh"

#include "Randomize.hh"
#include <ctime>
#include <random>

PMPrimaryGenerator::PMPrimaryGenerator() {
    fParticleGun = new G4ParticleGun(1);

    // ----------
    // DEFINITION
    // ----------

    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    G4ParticleDefinition* particle = particleTable->FindParticle("mu+");
    fParticleGun->SetParticleDefinition(particle);

    // --------
    // MOMENTUM
    // --------

    //G4double Mom_rand = (2.*MeV * G4UniformRand())) + 27.0*MeV;
    fParticleGun->SetParticleMomentum(28.*MeV);

    /*
    G4double mom_x = sin(theta) * cos(phi);
    G4double mom_y = sin(theta) * sin(phi);
    G4double mom_z = -cos(theta);
    */
    
    // ------------------
    // MOMENTUM DIRECTION
    // ------------------

    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0, 0, -1));

    // -----------------
    // PARTICLE POSITION
    // -----------------

    fParticleGun->SetParticlePosition(G4ThreeVector(0.0, 0.0, 26*um));
}

PMPrimaryGenerator::~PMPrimaryGenerator() {
    delete fParticleGun;
}

void PMPrimaryGenerator::GeneratePrimaries(G4Event * anEvent) {
    // ---------------
    // GENERATOR INPUT
    // ---------------

    fParticleGun->GeneratePrimaryVertex(anEvent);
}


