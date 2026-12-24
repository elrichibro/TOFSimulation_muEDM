#include "PMPhysicsList.hh"
#include "G4OpticalParameters.hh"

PMPhysicsList::PMPhysicsList() {
    
    // ----------
    // EM PHYSICS
    // ----------
    
    RegisterPhysics(new G4EmStandardPhysics_option4());
    
    // -------------
    // DECAY PHYSICS
    // -------------

    RegisterPhysics(new G4DecayPhysics());
    
    // ---------------
    // OPTICAL PHYSICS
    // ---------------
    
    RegisterPhysics(new G4OpticalPhysics());
    G4OpticalParameters::Instance()->SetScintFiniteRiseTime(true);

}

PMPhysicsList::~PMPhysicsList() {}