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

    SetUserAction(new PMSteppingAction(eventAction, fConfig_cfg));

    SetUserAction(new PMTrackingAction());
}
