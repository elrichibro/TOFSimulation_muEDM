// Header file for the class PMPrimaryGenerator 
#include "PMPrimaryGenerator.hh"

// Geant4 Class
#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"
#include "Randomize.hh"

PMPrimaryGenerator::PMPrimaryGenerator(const particle_cfg& particle) {
    fParticleGun = new G4ParticleGun(1);

    // ----------
    // DEFINITION
    // ----------

    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    G4ParticleDefinition* particle_def = particleTable->FindParticle(particle.particle);

    if(particle_def == nullptr) {
        std::cout << "ERROR: Particle not found: " << particle.particle << std::endl;
        return;
    }

    fParticleGun->SetParticleDefinition(particle_def);

    const std::vector<double>& p = particle.gun.gun_position;
    fPosition = G4ThreeVector(p[0], p[1], p[2]) * mm;
    
    fSigma_x = particle.gun.sigma_x * mm;
    fSigma_y = particle.gun.sigma_y * mm;

    fMomentum = particle.momentum.central_val * MeV;
    fSigma_mom = particle.momentum.sigma_mom * MeV;

    const std::vector<double>& d = particle.momentum.mom_direction;
    fDirection = G4ThreeVector(d[0], d[1], d[2]).unit();
    
    fSigma_theta = particle.momentum.sigma_theta * mrad;

}

PMPrimaryGenerator::~PMPrimaryGenerator() {
    delete fParticleGun;
}

void PMPrimaryGenerator::GeneratePrimaries(G4Event * anEvent) {
    
    // --------
    // MOMENTUM
    // --------

    G4double mom_value = G4RandGauss::shoot(fMomentum, fSigma_mom);
    fParticleGun->SetParticleMomentum(mom_value * MeV);

    /*
    G4double mom_x = sin(theta) * cos(phi);
    G4double mom_y = sin(theta) * sin(phi);
    G4double mom_z = -cos(theta);
    */
    
    // ------------------
    // MOMENTUM DIRECTION
    // ------------------

    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(fDirection[0], fDirection[1], fDirection[2]));

    // -----------------
    // PARTICLE POSITION
    // -----------------

    G4double x = G4RandGauss::shoot(fPosition.x(), fSigma_x);
    G4double y = G4RandGauss::shoot(fPosition.y(), fSigma_y);
    fParticleGun->SetParticlePosition(G4ThreeVector(x, y, fPosition.z()));
        
    // ---------------
    // GENERATOR INPUT
    // ---------------

    fParticleGun->GeneratePrimaryVertex(anEvent);
}


