#ifndef PMSTEPPINGACTION_HH
#define PMSTEPPINGACTION_HH

#include "G4UserSteppingAction.hh"
#include "G4Step.hh"

#include "Configure.hh"

class G4VPhysicalVolume;
class G4OpBoundaryProcess;
class PMEventAction;

class PMSteppingAction : public G4UserSteppingAction{
    private:
        G4int reflexion_counter = 0;
        G4int photon_counter = 0;

        G4double half_x = -1.;
        G4double half_y = -1.;
        G4double half_z = -1.;

        G4VPhysicalVolume* detector_volume = nullptr;
        G4VPhysicalVolume* world_volume = nullptr;

        G4OpBoundaryProcess* boundary = nullptr;

        PMEventAction* fEvent_action = nullptr;

        const config_cfg& fConfig_cfg;

    public:
        PMSteppingAction(PMEventAction* eventAction, const config_cfg& cfg);
        ~PMSteppingAction();

        virtual void UserSteppingAction(const G4Step* step);

        G4int Get_reflexion_counter() {return reflexion_counter;};
        void Set_reflexion_counter(G4int value) {reflexion_counter = value;};

        G4int Get_photon_counter() {return photon_counter;};
        void Set_photon_counter(G4int value) {photon_counter = value;};

        G4double Get_half_x() {return half_x;};
        void Set_half_x(G4double value) {half_x = value;};

        G4double Get_half_y() {return half_y;};
        void Set_half_y(G4double value) {half_y = value;};

        G4double Get_half_z() {return half_z;};
        void Set_half_z(G4double value) {half_z = value;};

        G4VPhysicalVolume* Get_detector_volume() {return detector_volume;};
        void Set_detector_volume(G4VPhysicalVolume* value) {detector_volume = value;};

        G4VPhysicalVolume* Get_world_volume() {return world_volume;};
        void Set_world_volume(G4VPhysicalVolume* value) {world_volume = value;};

        G4OpBoundaryProcess* Get_boundary() {return boundary;};
        void Set_boundary(G4OpBoundaryProcess* value) {boundary = value;};
};

#endif
