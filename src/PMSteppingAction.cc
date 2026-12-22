#include "PMSteppingAction.hh"
#include "PMEventAction.hh"

#include "G4Track.hh"
#include "G4OpticalPhoton.hh"
#include "G4VProcess.hh"

#include "G4VPhysicalVolume.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4LogicalVolume.hh"
#include "G4Box.hh"

#include "G4OpBoundaryProcess.hh"

#include "G4ProcessManager.hh"

#include "G4AnalysisManager.hh"

#include "G4SystemOfUnits.hh"

#include <cmath>

PMSteppingAction::PMSteppingAction(PMEventAction* eventAction, const config_cfg& cfg) : fEvent_action(eventAction), fConfig_cfg(cfg) {}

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
        half_x = box->GetXHalfLength();
        half_y = box->GetYHalfLength();
        half_z = box->GetZHalfLength();
    }

    G4Track* track = step->GetTrack();
    G4StepPoint* prePoint = step->GetPreStepPoint();
    G4StepPoint* postPoint = step->GetPostStepPoint();

    if(!(track->GetDefinition() == G4OpticalPhoton::Definition())) {
        if(prePoint->GetPhysicalVolume() == detector_volume) {
            fEvent_action->Add_edep(step->GetTotalEnergyDeposit());
        }
        if((prePoint->GetPhysicalVolume() == detector_volume) && (postPoint->GetPhysicalVolume() == world_volume)) {
            track->SetTrackStatus(fStopAndKill);
        }
        return;
    }

    if(track->GetCurrentStepNumber() == 1) {
        photon_counter++;
        reflexion_counter = 0;

        fEvent_action->Get_stats().photons++;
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

        const geometry_cfg& geo = fConfig_cfg.detector.geometry;

        G4double x = pos.x() - geo.scint_pos[0]*mm;
        G4double y = pos.y() - geo.scint_pos[1]*mm;
        G4double z = pos.z() - geo.scint_pos[2]*mm;

        G4bool on_top = std::abs(z - half_z) < 1.*nm;
        G4bool on_bot = std::abs(z + half_z) < 1.*nm;

        G4bool on_lat_Xplus = std::abs(x - half_x) < 1.*nm;
        G4bool on_lat_Xminus = std::abs(x + half_x) < 1.*nm;

        G4bool on_lat_Yplus = std::abs(y - half_y) < 1.*nm;
        G4bool on_lat_Yminus = std::abs(y + half_y) < 1.*nm;

        if ((status == TotalInternalReflection) || (status == FresnelReflection) || (status == LobeReflection) || (status == SpikeReflection) ||
            (status == BackScattering) || (status == LambertianReflection)) {
            
            reflexion_counter++;

            if(on_top) {
                analysisManager->FillH2(0, x, y);
            }

            if(on_bot) {
                analysisManager->FillH2(1, x, y);
            }

            if(on_lat_Yplus) {
                analysisManager->FillH2(4, x, z);
            }

            if(on_lat_Xplus) {
                analysisManager->FillH2(5, y, z);
            }

            if(on_lat_Yminus) {
                analysisManager->FillH2(8, x, z);
            }

            if(on_lat_Xminus) {
                analysisManager->FillH2(9, y, z);
            }

        } else if (status == FresnelRefraction) {
            if(on_top) {
                fEvent_action->Get_stats().exit_top++;
                analysisManager->FillH2(2, x, y);
            }

            if(on_bot) {
                fEvent_action->Get_stats().exit_bot++;
                analysisManager->FillH2(3, x, y);
            }

            if(on_lat_Yplus) {
                fEvent_action->Get_stats().exit_Yplus++;
                analysisManager->FillH2(6, x, z);
            }

            if(on_lat_Xplus) {
                fEvent_action->Get_stats().exit_Xplus++;
                analysisManager->FillH2(7, y, z);
            }

            if(on_lat_Yminus) {
                fEvent_action->Get_stats().exit_Yminus++;
                analysisManager->FillH2(10, x, z);
            }

            if(on_lat_Xminus) {
                fEvent_action->Get_stats().exit_Xminus++;
                analysisManager->FillH2(11, y, z);
            }

            track->SetTrackStatus(fStopAndKill);
        }
    }

    if(reflexion_counter > fConfig_cfg.operation.photon_map.max_bounces) {
        track->SetTrackStatus(fStopAndKill);
        fEvent_action->Get_stats().killed_max_bounces++;
    }

    const G4VProcess* process = postPoint->GetProcessDefinedStep();
    if ((process != nullptr) && (process->GetProcessName() == "OpAbsorption")) {
        fEvent_action->Get_stats().absorbed++;
    }

    if(track->GetTrackStatus() == fStopAndKill) {
        analysisManager->FillH1(1, reflexion_counter);
    }
}
