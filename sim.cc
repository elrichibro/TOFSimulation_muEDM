#include "G4RunManager.hh"
#include "G4RunManagerFactory.hh"
#include "G4UIExecutive.hh"
#include "G4UImanager.hh"
#include "G4VisManager.hh"
#include "G4VisExecutive.hh"
#include "Randomize.hh"

#include "PMDetectorConstruction.hh"
#include "PMPhysicsList.hh"
#include "PMActionInitialization.hh"

#include "Configure.hh"

#include <iostream>
#include <string>
#include <random>

int main(int argc, char** argv) {

    config_cfg cfg;
    std::string json_path = "";

    int verbose = 0;
    bool visualize = false;

    // ---------
    // INTERFACE
    // ---------

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg.rfind(".json") != std::string::npos) {
            json_path = arg;
        } else if ((arg == "--verbose") || (arg == "-v")) {
            verbose = 1;
        } else if ((arg == "--visualize") || (arg == "-vis")) {
            visualize = true;
        } else {
            std::cout << "ERROR: invalid input command, please try again, exiting.\n" << std::endl;
            return 1;
        }
    }

    if (json_path == "") {
        std::cout << "Usage: " << argv[0] << " config.json [-v] [-vis]" << std::endl;
        return 1;
    }

    if (Configure(cfg, json_path) != 0) {
        std::cout << "Configurations fails, check needed, exiting." << std::endl;
        return 1;
    }

    if (cfg.general.verbose) {
        verbose = 1;
    }

    if (cfg.general.visualize) {
        visualize = true;
    }

    // ----
    // SEED
    // ----

    int seed = cfg.run.seed;
    if (seed == 0) {
        std::random_device rd;
        seed = rd() & 0x7fffffff;
    }
    cfg.run.seed = seed;

    // Verbose JSON configuration
    if (verbose) {
        Verbose_config(cfg);
    }

    // ---------------
    // SIMULATION BODY
    // ---------------

    G4UIExecutive* ui = nullptr;
    if (visualize) {
        ui = new G4UIExecutive(argc, argv);

        cfg.detector.scintillator.light_yield = 1000;
        G4cout << "WARNING: visualization mode, light_yield forced to 100 ph/MeV" << G4endl;
    }

    G4RunManager* runManager = G4RunManagerFactory::CreateRunManager(G4RunManagerType::Default);
    runManager->SetNumberOfThreads(cfg.run.threads);

    G4Random::setTheSeed(seed);
    G4cout << "Seed: " << seed << G4endl;

    runManager->SetUserInitialization(new PMDetectorConstruction(cfg));
    runManager->SetUserInitialization(new PMPhysicsList());
    runManager->SetUserInitialization(new PMActionInitialization(cfg));

    runManager->Initialize();

    G4VisManager* visManager = nullptr;
    G4UImanager* UImanager = G4UImanager::GetUIpointer();

    if (ui) {
        visManager = new G4VisExecutive();
        visManager->Initialize();

        UImanager->ApplyCommand("/control/execute vis.mac");
        ui->SessionStart();
        delete ui;
    } else {
        UImanager->ApplyCommand("/run/printProgress 100");
        runManager->BeamOn(cfg.run.n_events);
    }

    delete visManager;
    delete runManager;
    return 0;
}
