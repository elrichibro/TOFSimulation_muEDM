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

// ----------------
// PMSteppingAction
// ----------------

PMSteppingAction::PMSteppingAction(PMEventAction* eventAction, const config_cfg& cfg) : fEvent_action(eventAction), fConfig_cfg(cfg), 
    fFirst_hit(cfg.operation.photon_map.first_hit) {

    const scintillator_cfg& scint = fConfig_cfg.detector.scintillator;
    scint_pos = G4ThreeVector(scint.pos[0] * mm, scint.pos[1] * mm, scint.pos[2] * mm);

}

PMSteppingAction::~PMSteppingAction() {}

G4bool PMSteppingAction::CommonStep(const G4Step* step) {    
    if(world_volume == nullptr) {
        world_volume = G4PhysicalVolumeStore::GetInstance()->GetVolume("physWorld");
    }

    if(scint_volume == nullptr) {
        scint_volume = G4PhysicalVolumeStore::GetInstance()->GetVolume("physScintillator");
    }

    if(glue_volume == nullptr) {
        glue_volume = G4PhysicalVolumeStore::GetInstance()->GetVolume("physGlue");
    }

    if(lightguide_volume == nullptr) {
        lightguide_volume = G4PhysicalVolumeStore::GetInstance()->GetVolume("physLightGuide");
    }

    if(scint_half_z < 0.) {
        G4Box* box = dynamic_cast<G4Box*>(scint_volume->GetLogicalVolume()->GetSolid());
        scint_half_x = box->GetXHalfLength();
        scint_half_y = box->GetYHalfLength();
        scint_half_z = box->GetZHalfLength();
    }

    G4Track* track = step->GetTrack();
    G4StepPoint* prePoint = step->GetPreStepPoint();
    G4StepPoint* postPoint = step->GetPostStepPoint();
    
    if(!(track->GetDefinition() == G4OpticalPhoton::Definition())) {
        if(prePoint->GetPhysicalVolume() == scint_volume) {
            fEvent_action->Add_edep(step->GetTotalEnergyDeposit());

            if(postPoint->GetPhysicalVolume() == world_volume) {
                track->SetTrackStatus(fStopAndKill);
            }
        }
        return false;
    }

    if (boundary == nullptr) {
        G4ProcessManager* pm = G4OpticalPhoton::Definition()->GetProcessManager();
        G4ProcessVector* procs = pm->GetProcessList();

        for (G4int i = 0; i < (G4int)procs->entries(); ++i) {
            G4VProcess* p = (*procs)[i];
            if (p->GetProcessName() == "OpBoundary") {
                boundary = dynamic_cast<G4OpBoundaryProcess*>(p);
            } else if (p->GetProcessName() == "OpAbsorption") {
                absorption = p;
            }
        }
    }

    if(track->GetCurrentStepNumber() == 1) {
        fEvent_action->Get_stats().photons++;
    }

    return true;
}

// -------------------------
// PMPhotonMapSteppingAction
// -------------------------

PMPhotonMapSteppingAction::PMPhotonMapSteppingAction(PMEventAction* eventAction, const config_cfg& cfg) : PMSteppingAction(eventAction, cfg) {}

PMPhotonMapSteppingAction::~PMPhotonMapSteppingAction() {}

void PMPhotonMapSteppingAction::UserSteppingAction(const G4Step* step) {
    if(!CommonStep(step)) {
        return;
    }
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    G4Track* track = step->GetTrack();
    G4StepPoint* prePoint = step->GetPreStepPoint();
    G4StepPoint* postPoint = step->GetPostStepPoint();

    if(track->GetCurrentStepNumber() == 1) {
        reflexion_counter = 0;
    }

    if (postPoint->GetStepStatus() == fGeomBoundary) {
        G4OpBoundaryProcessStatus status = boundary->GetStatus();
        G4ThreeVector pos = postPoint->GetPosition();

        G4ThreeVector new_pos = pos - scint_pos;

        G4bool on_top = std::abs(new_pos.z() - scint_half_z) < 1.*nm;
        G4bool on_bot = std::abs(new_pos.z() + scint_half_z) < 1.*nm;

        G4bool on_lat_Xplus = std::abs(new_pos.x() - scint_half_x) < 1.*nm;
        G4bool on_lat_Xminus = std::abs(new_pos.x() + scint_half_x) < 1.*nm;

        G4bool on_lat_Yplus = std::abs(new_pos.y() - scint_half_y) < 1.*nm;
        G4bool on_lat_Yminus = std::abs(new_pos.y() + scint_half_y) < 1.*nm;

        if ((status == TotalInternalReflection) || (status == FresnelReflection) || (status == LobeReflection) || (status == SpikeReflection) ||
            (status == BackScattering) || (status == LambertianReflection)) {
            
            reflexion_counter++;

            if(on_top) {
                analysisManager->FillH2(0, new_pos.x(), new_pos.y());
            } else if(on_bot) {
                analysisManager->FillH2(1, new_pos.x(), new_pos.y());
            } else if(on_lat_Yplus) {
                analysisManager->FillH2(4, new_pos.x(), new_pos.z());
            } else if(on_lat_Xplus) {
                analysisManager->FillH2(5, new_pos.y(), new_pos.z());
            } else if(on_lat_Yminus) {
                analysisManager->FillH2(8, new_pos.x(), new_pos.z());
            } else if(on_lat_Xminus) {
                analysisManager->FillH2(9, new_pos.y(), new_pos.z());
            }

        } else if (status == FresnelRefraction) {
            if(on_top) {
                fEvent_action->Get_stats().exit_top++;
                analysisManager->FillH2(2, new_pos.x(), new_pos.y());
            } else if(on_bot) {
                fEvent_action->Get_stats().exit_bot++;
                analysisManager->FillH2(3, new_pos.x(), new_pos.y());
            } else if(on_lat_Yplus) {
                fEvent_action->Get_stats().exit_Yplus++;
                analysisManager->FillH2(6, new_pos.x(), new_pos.z());
            } else if(on_lat_Xplus) {
                fEvent_action->Get_stats().exit_Xplus++;
                analysisManager->FillH2(7, new_pos.y(), new_pos.z());
            } else if(on_lat_Yminus) {
                fEvent_action->Get_stats().exit_Yminus++;
                analysisManager->FillH2(10, new_pos.x(), new_pos.z());
            } else if(on_lat_Xminus) {
                fEvent_action->Get_stats().exit_Xminus++;
                analysisManager->FillH2(11, new_pos.y(), new_pos.z());
            }

            track->SetTrackStatus(fStopAndKill);
        }
    }

    if(reflexion_counter > fConfig_cfg.operation.photon_map.max_bounces) {
        track->SetTrackStatus(fStopAndKill);
        fEvent_action->Get_stats().killed_max_bounces++;
    }

    if (postPoint->GetProcessDefinedStep() == absorption ) {
        fEvent_action->Get_stats().absorbed++;
    }

    if(track->GetTrackStatus() == fStopAndKill) {
        analysisManager->FillH1(1, reflexion_counter);
    }
}

// -----------------------------------
// PMPhotonMapLightGuideSteppingAction
// -----------------------------------

PMPhotonMapLightGuideSteppingAction::PMPhotonMapLightGuideSteppingAction(PMEventAction* eventAction, const config_cfg& cfg) : 
PMSteppingAction(eventAction, cfg) {
    const scintillator_cfg& scint = fConfig_cfg.detector.scintillator;
    const light_guide_cfg& lg = fConfig_cfg.detector.light_guide;

    x_offset = (scint.size[0]/2 + lg.gap + lg.wall) * mm;
    y_offset = (scint.size[1]/2 + lg.gap + lg.wall) * mm;
    z_offset = (scint.size[2]/2 + lg.border - lg.height) * mm;
}

PMPhotonMapLightGuideSteppingAction::~PMPhotonMapLightGuideSteppingAction() {}

void PMPhotonMapLightGuideSteppingAction::UserSteppingAction(const G4Step* step) {
    if(!CommonStep(step)) {
        return;
    }

    G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();

    G4Track* track = step->GetTrack();
    G4StepPoint* prePoint = step->GetPreStepPoint();
    G4StepPoint* postPoint = step->GetPostStepPoint();

    if(track->GetCurrentStepNumber() == 1) {
        reflexion_counter = 0;
    }

    if (postPoint->GetStepStatus() == fGeomBoundary) {
        G4OpBoundaryProcessStatus status = boundary->GetStatus();
        G4ThreeVector pos = postPoint->GetPosition();

        G4VPhysicalVolume* preVolume = prePoint->GetPhysicalVolume();
        G4VPhysicalVolume* postVolume = postPoint->GetPhysicalVolume();

        G4bool is_reflection = (status == TotalInternalReflection) || (status == FresnelReflection) || (status == LobeReflection) || 
        (status == SpikeReflection) || (status == BackScattering) || (status == LambertianReflection);

        if(is_reflection) {
            reflexion_counter++;
        }

        G4bool escaped = (status == FresnelRefraction) && (postVolume == world_volume);
        G4bool counted = false;
        
        if(preVolume == lightguide_volume) {
            G4ThreeVector new_pos = pos - scint_pos;

            G4bool lg_on_lat_Xplus = std::abs(new_pos.x() - x_offset) < 1.0 * nm;
            G4bool lg_on_lat_Xminus = std::abs(new_pos.x() + x_offset) < 1.0 * nm;

            G4bool lg_on_lat_Yplus = std::abs(new_pos.y() - y_offset) < 1.0 * nm;
            G4bool lg_on_lat_Yminus = std::abs(new_pos.y() + y_offset) < 1.0 * nm;

            G4bool lg_on_top = std::abs(new_pos.z() - z_offset) < 1.0 * nm;
            
            if(fFirst_hit && (lg_on_top || lg_on_lat_Xplus || lg_on_lat_Xminus || lg_on_lat_Yplus || lg_on_lat_Yminus)) {
                if(lg_on_top) {
                    analysisManager->FillH2(0, new_pos.x(), new_pos.y());
                    fEvent_action->Get_stats().exit_top++;
                } else if(lg_on_lat_Yplus) {
                    analysisManager->FillH2(2, new_pos.x(), new_pos.z());
                    fEvent_action->Get_stats().exit_Yplus++;
                } else if(lg_on_lat_Xplus) {
                    analysisManager->FillH2(4, new_pos.y(), new_pos.z());
                    fEvent_action->Get_stats().exit_Xplus++;
                } else if(lg_on_lat_Yminus) {
                    analysisManager->FillH2(6, new_pos.x(), new_pos.z());
                    fEvent_action->Get_stats().exit_Yminus++;
                } else if(lg_on_lat_Xminus) {
                    analysisManager->FillH2(8, new_pos.y(), new_pos.z());
                    fEvent_action->Get_stats().exit_Xminus++;
                }
                
                track->SetTrackStatus(fStopAndKill);
                return;
            }

            if(is_reflection) {
                if(lg_on_top) {
                    analysisManager->FillH2(0, new_pos.x(), new_pos.y());
                } else if(lg_on_lat_Yplus) {
                    analysisManager->FillH2(2, new_pos.x(), new_pos.z());
                } else if(lg_on_lat_Xplus) {
                    analysisManager->FillH2(4, new_pos.y(), new_pos.z());
                } else if(lg_on_lat_Yminus) {
                    analysisManager->FillH2(6, new_pos.x(), new_pos.z());
                } else if(lg_on_lat_Xminus) {
                    analysisManager->FillH2(8, new_pos.y(), new_pos.z());
                }

            } else if (escaped) {
                counted = (lg_on_top || lg_on_lat_Xplus || lg_on_lat_Xminus || lg_on_lat_Yplus || lg_on_lat_Yminus);
                
                if(lg_on_top) {
                    fEvent_action->Get_stats().exit_top++;
                    analysisManager->FillH2(1, new_pos.x(), new_pos.y());
                } else if(lg_on_lat_Yplus) {
                    fEvent_action->Get_stats().exit_Yplus++;
                    analysisManager->FillH2(3, new_pos.x(), new_pos.z());
                } else if(lg_on_lat_Xplus) {
                    fEvent_action->Get_stats().exit_Xplus++;
                    analysisManager->FillH2(5, new_pos.y(), new_pos.z());
                } else if(lg_on_lat_Yminus) {
                    fEvent_action->Get_stats().exit_Yminus++;
                    analysisManager->FillH2(7, new_pos.x(), new_pos.z());
                } else if(lg_on_lat_Xminus) {
                    fEvent_action->Get_stats().exit_Xminus++;
                    analysisManager->FillH2(9, new_pos.y(), new_pos.z());
                }
            }    
        }
        
        if(escaped) {
            track->SetTrackStatus(fStopAndKill);
            if(!counted) {
                fEvent_action->Get_stats().exit_other++;
            }
        }
    }

    if(reflexion_counter > fConfig_cfg.operation.photon_map.max_bounces) {
        track->SetTrackStatus(fStopAndKill);
        fEvent_action->Get_stats().killed_max_bounces++;
    }

    if (postPoint->GetProcessDefinedStep() == absorption ) {
        fEvent_action->Get_stats().absorbed++;
    }

    if(track->GetTrackStatus() == fStopAndKill) {
        analysisManager->FillH1(1, reflexion_counter);
    }
}
