// Header file for the class PMPrimaryGenerator 
#include "PMPrimaryGenerator.hh"

// Geant4 Class
#include "G4PhysicalConstants.hh"

#include "Randomize.hh"
#include <ctime>
#include <random>

PMPrimaryGenerator::PMPrimaryGenerator(const particle_cfg& particle) : fParticle_cfg(particle) {
    fParticleGun = new G4ParticleGun(1);

    // ----------
    // DEFINITION
    // ----------

    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    G4ParticleDefinition* particle_def = particleTable->FindParticle(fParticle_cfg.particle);
    fParticleGun->SetParticleDefinition(particle_def);

    // --------
    // MOMENTUM
    // --------

    //G4double Mom_rand = (2.*MeV * G4UniformRand())) + 27.0*MeV;
    fParticleGun->SetParticleMomentum(fParticle_cfg.momentum*MeV);

    /*
    G4double mom_x = sin(theta) * cos(phi);
    G4double mom_y = sin(theta) * sin(phi);
    G4double mom_z = -cos(theta);
    */
    
    // ------------------
    // MOMENTUM DIRECTION
    // ------------------

    G4ThreeVector mom_direction = {fParticle_cfg.mom_direction[0], fParticle_cfg.mom_direction[1], fParticle_cfg.mom_direction[2]};
    fParticleGun->SetParticleMomentumDirection(mom_direction);

    // -----------------
    // PARTICLE POSITION
    // -----------------

    G4ThreeVector gun_position = {fParticle_cfg.gun_position[0], fParticle_cfg.gun_position[1], fParticle_cfg.gun_position[2]};
    fParticleGun->SetParticlePosition(gun_position);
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


