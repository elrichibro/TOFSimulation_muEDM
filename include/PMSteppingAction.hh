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

    protected:
        PMEventAction* fEvent_action = nullptr;
        const config_cfg& fConfig_cfg;

        G4ThreeVector scint_pos;

        G4double scint_half_x = -1.;
        G4double scint_half_y = -1.;
        G4double scint_half_z = -1.;

        G4bool fFirst_hit = false;
        
        G4VPhysicalVolume* world_volume = nullptr;
        G4VPhysicalVolume* scint_volume = nullptr;
        G4VPhysicalVolume* glue_volume = nullptr;
        G4VPhysicalVolume* lightguide_volume = nullptr;


        G4OpBoundaryProcess* boundary = nullptr;
        G4VProcess* absorption = nullptr;

        G4bool CommonStep(const G4Step* step);

    public:
        PMSteppingAction(PMEventAction* eventAction, const config_cfg& cfg);
        ~PMSteppingAction();
};



class PMPhotonMapSteppingAction : public PMSteppingAction {
    private:
        G4int reflexion_counter = 0;


    public:
        PMPhotonMapSteppingAction(PMEventAction* eventAction, const config_cfg& cfg);
        ~PMPhotonMapSteppingAction();

        void UserSteppingAction(const G4Step* step) override;

        /*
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
        */

};


class PMPhotonMapLightGuideSteppingAction : public PMSteppingAction {
    private:
        G4int reflexion_counter = 0;
        G4double x_offset = 0, y_offset = 0, z_offset;

    public:
        PMPhotonMapLightGuideSteppingAction(PMEventAction* eventAction, const config_cfg& cfg);
        ~PMPhotonMapLightGuideSteppingAction();

        void UserSteppingAction(const G4Step* step) override;
};

#endif
