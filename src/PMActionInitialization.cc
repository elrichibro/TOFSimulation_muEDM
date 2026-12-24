#include "PMActionInitialization.hh"
#include "PMSteppingAction.hh"

#include "PMPrimaryGenerator.hh"
#include "PMRunAction.hh"
#include "PMEventAction.hh"
#include "PMTrackingAction.hh"

PMActionInitialization::PMActionInitialization(const config_cfg& cfg) : fConfig_cfg(cfg) {}

PMActionInitialization::~PMActionInitialization() {}

void PMActionInitialization::BuildForMaster() const {
    PMRunAction *runAction = new PMRunAction(fConfig_cfg);
    SetUserAction(runAction);
}

void PMActionInitialization::Build() const {
    PMPrimaryGenerator *generator = new PMPrimaryGenerator(fConfig_cfg.particle_gun);
    SetUserAction(generator);

    PMRunAction* runAction = new PMRunAction(fConfig_cfg);
    SetUserAction(runAction);

    PMEventAction* eventAction = new PMEventAction(runAction);
    SetUserAction(eventAction);

    if(fConfig_cfg.general.mode == operation_mode_t::photon_map_base) {
        SetUserAction(new PMPhotonMapSteppingAction(eventAction, fConfig_cfg));
    } else if (fConfig_cfg.general.mode == operation_mode_t::photon_map_LightGuide) {
        SetUserAction(new PMPhotonMapLightGuideSteppingAction(eventAction, fConfig_cfg));
    }

    SetUserAction(new PMTrackingAction());
}
