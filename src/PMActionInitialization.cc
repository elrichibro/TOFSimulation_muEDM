#include "PMActionInitialization.hh"
#include "PMSteppingAction.hh"  

PMActionInitialization::PMActionInitialization()
{}

PMActionInitialization::~PMActionInitialization()
{}

void PMActionInitialization::BuildForMaster() const {
    PMRunAction *runAction = new PMRunAction();
    SetUserAction(runAction);
}

void PMActionInitialization::Build() const {
    PMPrimaryGenerator *generator = new PMPrimaryGenerator();
    SetUserAction(generator);

    PMRunAction* runAction = new PMRunAction();
    SetUserAction(runAction);

    PMEventAction* eventAction = new PMEventAction();
    SetUserAction(eventAction);

    SetUserAction(new PMSteppingAction(eventAction));
    SetUserAction(new PMTrackingAction());
}
