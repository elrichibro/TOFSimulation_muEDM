#ifndef PMACTIONINITIALIZATION_HH
#define PMACTIONINITIALIZATION_HH

#include "G4VUserActionInitialization.hh"

#include "Configure.hh"


class PMActionInitialization : public G4VUserActionInitialization {
    private:
        const config_cfg& fConfig_cfg;
        
    public:
        PMActionInitialization(const config_cfg& cfg);
        ~PMActionInitialization();

        virtual void BuildForMaster() const;
        virtual void Build() const;
};

#endif
