#include "PMSteppingAction.hh"
#include "PMEventAction.hh"

#include "G4Track.hh"
#include "G4OpticalPhoton.hh"

#include "G4VPhysicalVolume.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4LogicalVolume.hh"
#include "G4Box.hh"

#include "G4OpBoundaryProcess.hh"

#include "G4ProcessManager.hh"

#include "G4AnalysisManager.hh"

#include "G4SystemOfUnits.hh"

#include <cmath>

PMSteppingAction::PMSteppingAction(PMEventAction* eventAction) : event_action(eventAction) {}
PMSteppingAction::~PMSteppingAction() {}

void PMSteppingAction::UserSteppingAction(const G4Step* step) {
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    if(detector_volume == nullptr) {
        detector_volume = G4PhysicalVolumeStore::GetInstance()->GetVolume("physScintillator");
    }

    if(world_volume == nullptr) {
        world_volume = G4PhysicalVolumeStore::GetInstance()->GetVolume("physWorld");
    }

    if(half_z < 0.) {
        G4Box* box = dynamic_cast<G4Box*>(detector_volume->GetLogicalVolume()->GetSolid());
        half_z = box->GetZHalfLength();
    }

    G4Track* track = step->GetTrack();
    G4StepPoint* prePoint = step->GetPreStepPoint();
    G4StepPoint* postPoint = step->GetPostStepPoint();

    if(!(track->GetDefinition() == G4OpticalPhoton::Definition())) {
        if(prePoint->GetPhysicalVolume() == detector_volume) {
            event_action->Add_edep(step->GetTotalEnergyDeposit());
        }
        if((prePoint->GetPhysicalVolume() == detector_volume) && (postPoint->GetPhysicalVolume() == world_volume)) {
            track->SetTrackStatus(fStopAndKill);
        }
        return;
    }

    if(track->GetCurrentStepNumber() == 1) {
        photon_counter++;
        reflexion_counter = 0;
    }

    if (boundary == nullptr) {
        G4ProcessManager* pm = G4OpticalPhoton::Definition()->GetProcessManager();
        G4ProcessVector* procs = pm->GetProcessList();

        for (G4int i = 0; i < (G4int)procs->entries(); ++i) {
            G4VProcess* p = (*procs)[i];
            if (p->GetProcessName() == "OpBoundary") {
                boundary = dynamic_cast<G4OpBoundaryProcess*>(p);
            }
        }
    }

    if (postPoint->GetStepStatus() == fGeomBoundary) {
        G4OpBoundaryProcessStatus status = boundary->GetStatus();
        G4ThreeVector pos = postPoint->GetPosition();

        G4bool on_top = std::abs(pos.z() - half_z) < 1.*nm;
        G4bool on_bot = std::abs(pos.z() + half_z) < 1.*nm;

        if ((status == TotalInternalReflection) || (status == FresnelReflection)) {
            reflexion_counter++;
            if(on_top) analysisManager->FillH2(0, pos.x(), pos.y());
            if(on_bot) analysisManager->FillH2(1, pos.x(), pos.y());

        } else if (status == FresnelRefraction) {
            if(on_top) analysisManager->FillH2(2, pos.x(), pos.y());
            if(on_bot) analysisManager->FillH2(3, pos.x(), pos.y());
            track->SetTrackStatus(fStopAndKill);
        }
    }

    if(reflexion_counter > 500) {
        track->SetTrackStatus(fStopAndKill);
    }

    if(track->GetTrackStatus() == fStopAndKill) {
        analysisManager->FillH1(1, reflexion_counter);
    }
}
