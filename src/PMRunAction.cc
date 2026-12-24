#include "PMRunAction.hh"
#include "G4RunManager.hh"
#include "G4AccumulableManager.hh"

#include <string>

PMRunAction::PMRunAction(const config_cfg& cfg) : fConfig_cfg(cfg) {

    // -----------
    // ACCUMULABLES
    // -----------

    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();

    accumulableManager->Register(fPhotons);

    accumulableManager->Register(fExit_top);
    accumulableManager->Register(fExit_bot);

    accumulableManager->Register(fExit_Xplus);
    accumulableManager->Register(fExit_Xminus);
    accumulableManager->Register(fExit_Yplus);
    accumulableManager->Register(fExit_Yminus);

    accumulableManager->Register(fKilled_max_bounces);
    accumulableManager->Register(fAbsorbed);
    
    accumulableManager->Register(fExitOther);

    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    G4int bins = fConfig_cfg.operation.photon_map.bins;
    G4int max_bounces = fConfig_cfg.operation.photon_map.max_bounces;

    G4double x = 0, y = 0, z = 0;
    G4double z_bot = 0, z_top = 0;

    if(fConfig_cfg.general.mode == operation_mode_t::photon_map_base) {
        x = fConfig_cfg.detector.scintillator.size[0]/2;
        y = fConfig_cfg.detector.scintillator.size[1]/2;
        z = fConfig_cfg.detector.scintillator.size[2]/2;
    } else if(fConfig_cfg.general.mode == operation_mode_t::photon_map_LightGuide) {
        x = fConfig_cfg.detector.scintillator.size[0]/2 + fConfig_cfg.detector.light_guide.gap + fConfig_cfg.detector.light_guide.wall;
        y = fConfig_cfg.detector.scintillator.size[1]/2 + fConfig_cfg.detector.light_guide.gap + fConfig_cfg.detector.light_guide.wall;
        z_top = fConfig_cfg.detector.scintillator.size[2]/2 + fConfig_cfg.detector.light_guide.border;
        z_bot = z_top - fConfig_cfg.detector.light_guide.height;    
    }


    // ---------
    // 2D HISTOS
    // ---------
    if(fConfig_cfg.general.mode == operation_mode_t::photon_map_base) {
        analysisManager->CreateH2("h_hits_top_surface", "Histogram hits (x, y) +Z", bins, -x*mm, x*mm, bins, -y*mm, y*mm);
        analysisManager->CreateH2("h_hits_bot_surface", "Histogram hits (x, y) -Z", bins, -x*mm, x*mm, bins, -y*mm, y*mm);

        analysisManager->CreateH2("h_hits_exit_top", "Histogram exit (x, y) +Z", bins, -x*mm, x*mm, bins, -y*mm, y*mm);
        analysisManager->CreateH2("h_hits_exit_bot", "Histogram exit (x, y) -Z", bins, -x*mm, x*mm, bins, -y*mm, y*mm);

        analysisManager->CreateH2("h_hits_lat_xz_plus", "Histogram hits (x, z) +Y", bins, -x*mm, x*mm, bins, -z*mm, z*mm);
        analysisManager->CreateH2("h_hits_lat_yz_plus", "Histogram hits (y, z) +X", bins, -y*mm, y*mm, bins, -z*mm, z*mm);

        analysisManager->CreateH2("h_hits_exit_lat_xz_plus", "Histogram exit (x, z) +Y", bins, -x*mm, x*mm, bins, -z*mm, z*mm);
        analysisManager->CreateH2("h_hits_exit_lat_yz_plus", "Histogram exit (y, z) +X", bins, -y*mm, y*mm, bins, -z*mm, z*mm);

        analysisManager->CreateH2("h_hits_lat_xz_minus", "Histogram hits (x, z) -Y", bins, -x*mm, x*mm, bins, -z*mm, z*mm);
        analysisManager->CreateH2("h_hits_lat_yz_minus", "Histogram hits (y, z) -X", bins, -y*mm, y*mm, bins, -z*mm, z*mm);

        analysisManager->CreateH2("h_hits_exit_lat_xz_minus", "Histogram exit (x, z) -Y", bins, -x*mm, x*mm, bins, -z*mm, z*mm);
        analysisManager->CreateH2("h_hits_exit_lat_yz_minus", "Histogram exit (y, z) -X", bins, -y*mm, y*mm, bins, -z*mm, z*mm);
    
    } else if(fConfig_cfg.general.mode == operation_mode_t::photon_map_LightGuide) {
        analysisManager->CreateH2("h_hits_top_surface", "Histogram hits (x, y) +Z", bins, -x * mm, x * mm, bins, -y * mm, y * mm);
        analysisManager->CreateH2("h_hits_exit_top", "Histogram exit (x, y) +Z", bins, -x * mm, x * mm, bins, -y * mm, y * mm);

        analysisManager->CreateH2("h_hits_lat_xz_plus", "Histogram hits (x, z) +Y", bins, -x * mm, x * mm, bins, z_bot * mm, z_top * mm);
        analysisManager->CreateH2("h_hits_exit_lat_xz_plus", "Histogram exit (x, z) +Y", bins, -x * mm, x * mm, bins, z_bot * mm, z_top * mm);
        
        analysisManager->CreateH2("h_hits_lat_yz_plus", "Histogram hits (y, z) +X", bins, -y * mm, y * mm, bins, z_bot * mm, z_top * mm);
        analysisManager->CreateH2("h_hits_exit_lat_yz_plus", "Histogram exit (y, z) +X", bins, -y * mm, y * mm, bins, z_bot * mm, z_top * mm);

        analysisManager->CreateH2("h_hits_lat_xz_minus", "Histogram hits (x, z) -Y", bins, -x * mm, x * mm, bins, z_bot * mm, z_top * mm);
        analysisManager->CreateH2("h_hits_exit_lat_xz_minus", "Histogram exit (x, z) -Y", bins, -x * mm, x * mm, bins, z_bot * mm, z_top * mm);
        
        analysisManager->CreateH2("h_hits_lat_yz_minus", "Histogram hits (y, z) -X", bins, -y * mm, y * mm, bins, z_bot * mm, z_top * mm);
        analysisManager->CreateH2("h_hits_exit_lat_yz_minus", "Histogram exit (y, z) -X", bins, -y * mm, y * mm, bins, z_bot * mm, z_top * mm);
    }

    // ---------
    // 1D HISTOS
    // ---------

    analysisManager->CreateH1("h_edep", "Histogram deposited energy", 300, 0, 300*keV);
    analysisManager->CreateH1("h_reflexions", "Histogram reflexions number", max_bounces + 2, 0, max_bounces + 2);
}

PMRunAction::~PMRunAction() {}

void PMRunAction::Add_event(const photon_stats& stats) {
    fPhotons += stats.photons;

    fExit_top += stats.exit_top;
    fExit_bot += stats.exit_bot;

    fExit_Xplus += stats.exit_Xplus;
    fExit_Xminus += stats.exit_Xminus;
    fExit_Yplus += stats.exit_Yplus;
    fExit_Yminus += stats.exit_Yminus;

    fKilled_max_bounces += stats.killed_max_bounces;
    fAbsorbed += stats.absorbed;

    fExitOther += stats.exit_other;
}

void PMRunAction::BeginOfRunAction(const G4Run *run) {
    G4AccumulableManager::Instance()->Reset();

    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    G4int runID = run->GetRunID();

    std::string name = fConfig_cfg.operation.photon_map.output + "_seed" + std::to_string(fConfig_cfg.run.seed) + "_run" + 
    std::to_string(runID) + ".root";
    
    if (!fConfig_cfg.general.visualize) {
        analysisManager->OpenFile(name);
    }
}

void PMRunAction::EndOfRunAction(const G4Run *run) {
    G4AccumulableManager::Instance()->Merge();
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    if (!fConfig_cfg.general.visualize) {
        analysisManager->Write();
        analysisManager->CloseFile();
    }

    if (!IsMaster()) {
        return;
    }

    G4int photons = fPhotons.GetValue();

    G4int exit_top = fExit_top.GetValue();
    G4int exit_bot = fExit_bot.GetValue();

    G4int exit_Xplus = fExit_Xplus.GetValue();
    G4int exit_Xminus = fExit_Xminus.GetValue();
    G4int exit_Yplus = fExit_Yplus.GetValue();
    G4int exit_Yminus = fExit_Yminus.GetValue();

    G4int exit_lat = exit_Xplus + exit_Xminus + exit_Yplus + exit_Yminus;

    G4int killed_max_bounces = fKilled_max_bounces.GetValue();
    G4int absorbed = fAbsorbed.GetValue();
    G4int exit_other = fExitOther.GetValue();

    G4int other = photons - exit_top - exit_bot - exit_lat - exit_other - killed_max_bounces - absorbed;

    G4double norm = 0.;
    
    if (photons > 0) {
        norm = 100./photons;
    }

    G4cout << G4endl;
    G4cout << "--------------------- PHOTON STATISTICS ---------------------" << G4endl;
    G4cout << " Events: " << run->GetNumberOfEvent() << G4endl;
    G4cout << " Photons: " << photons << G4endl;
    G4cout << " Exit top (+Z): " << exit_top << "  (" << exit_top*norm << " %)" << G4endl;
    G4cout << " Exit bottom (-Z): " << exit_bot << "  (" << exit_bot*norm << " %)" << G4endl;
    G4cout << " Exit lat +X: " << exit_Xplus << "  (" << exit_Xplus*norm << " %)" << G4endl;
    G4cout << " Exit lat -X: " << exit_Xminus << "  (" << exit_Xminus*norm << " %)" << G4endl;
    G4cout << " Exit lat +Y: " << exit_Yplus << "  (" << exit_Yplus*norm << " %)" << G4endl;
    G4cout << " Exit lat -Y: " << exit_Yminus << "  (" << exit_Yminus*norm << " %)" << G4endl;
    G4cout << " Exit lat tot: " << exit_lat << "  (" << exit_lat*norm << " %)" << G4endl;
    G4cout << " Killed max bounces: " << killed_max_bounces << "  (" << killed_max_bounces*norm << " %)" << G4endl;
    G4cout << " Absorbed: " << absorbed << "  (" << absorbed*norm << " %)" << G4endl;
    G4cout << " Exit Other : " << exit_other << "  (" << exit_other * norm << " %)" << G4endl;
    G4cout << " Other/difference : " << other << "  (" << other*norm << " %)" << G4endl;

    G4cout << "-------------------------------------------------------------" << G4endl;
    G4cout << G4endl;

}
