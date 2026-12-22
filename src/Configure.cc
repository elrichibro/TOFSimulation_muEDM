#include "Configure.hh"
#include <nlohmann/json.hpp>

#include <fstream>
#include <iostream>

// ------------------------------------------------------------------------------------------------------------------------------------

int Configure(config_cfg& value, const std::string& json_path) {
    std::ifstream file(json_path);
    
    // Check
    if (!file.is_open()) {
        std::cout << "ERROR: Cannot open: " << json_path << ", exiting.\n" << std::endl;
        return -1;
    }

    try {
        nlohmann::json json_obj;
        file >> json_obj;

        if(json_obj.contains("general")) {
            const auto& j = json_obj["general"];

            value.general.operation_mode = j.at("operation_mode").get<std::string>();
            value.general.verbose = j.value("verbose", value.general.verbose);
            value.general.visualize = j.value("visualize", value.general.visualize);
        }

        if(json_obj.contains("run")) {
            const auto& j = json_obj["run"];

            value.run.threads = j.at("threads").get<int>();
            value.run.seed = j.at("seed").get<int>();
            value.run.n_events = j.at("n_events").get<int>();
        }

        if(json_obj.contains("detector")) {
            const auto& geo = json_obj["detector"].at("geometry");

            value.detector.geometry.world_size = geo.at("world_size").get<std::vector<double>>();
            value.detector.geometry.world_pos = geo.at("world_pos").get<std::vector<double>>();
            value.detector.geometry.scint_size = geo.at("scint_size").get<std::vector<double>>();
            value.detector.geometry.scint_pos = geo.at("scint_pos").get<std::vector<double>>();

            const auto& opt = json_obj["detector"].at("optics");

            value.detector.optics.light_yield = opt.at("light_yield").get<int>();
            value.detector.optics.rindex = opt.at("rindex").get<double>();
            value.detector.optics.decay = opt.at("decay").get<double>();
            value.detector.optics.abs_length = opt.at("abs_length").get<double>();
            value.detector.optics.birks = opt.at("birks").get<double>();
            value.detector.optics.sigma_alpha = opt.at("sigma_alpha").get<double>();
        }

        if(json_obj.contains("particle_gun")) {
            const auto& j = json_obj["particle_gun"];

            value.particle_gun.particle = j.at("particle").get<std::string>();
            value.particle_gun.gun_position = j.at("gun_position").get<std::vector<double>>();
            value.particle_gun.momentum = j.at("momentum").get<double>();
            value.particle_gun.mom_direction = j.at("mom_direction").get<std::vector<double>>();
        }

        if(json_obj.contains("operation")) {
            const auto& pm = json_obj["operation"].at("photon_map");

            value.operation.photon_map.output = pm.at("output").get<std::string>();
            value.operation.photon_map.max_bounces = pm.at("max_bounces").get<int>();
            value.operation.photon_map.bins = pm.at("bins").get<int>();
        }
        
    } catch (const std::exception& except) {
        std::cout << "ERROR: " << except.what() << std::endl;
        return -1;
    }

    return 0;
}

// ------------------------------------------------------------------------------------------------------------------------------------

void Verbose_config(const config_cfg& value) {
    std::cout << "Init Verbose -> Loaded Configuration:" << std::endl;
    
    std::cout << "" << std::endl;
    
    // -------
    // General
    // -------
    
    std::cout << "General settings:" << std::endl;
    std::cout << "    Operation mode: " << value.general.operation_mode << std::endl;
    std::cout << "    Verbose mode: " << value.general.verbose << std::endl;
    std::cout << "    Visualize flag: " << value.general.visualize << std::endl;

    std::cout << "" << std::endl;    
    std::cout << "--------------------------------------------------------------------" << std::endl;
    std::cout << "" << std::endl;

    // ---
    // Run
    // ---

    std::cout << "Run settings:" << std::endl;
    std::cout << "    Threads: " << value.run.threads << std::endl;
    std::cout << "    Seed: " << value.run.seed << std::endl;
    std::cout << "    Events: " << value.run.n_events << std::endl;

    std::cout << "" << std::endl;    
    std::cout << "--------------------------------------------------------------------" << std::endl;
    std::cout << "" << std::endl;

    // --------
    // Detector
    // --------

    std::cout << "Detector setup:" << std::endl;

    std::cout << "    Geometry: " << std::endl;

    std::cout << "        World size: ";
    for (auto it : value.detector.geometry.world_size) {
        std::cout << it << " ";
    }
    std::cout << "" << std::endl;

    std::cout << "        World position: ";
    for (auto it : value.detector.geometry.world_pos) {
        std::cout << it << " ";
    }
    std::cout << "" << std::endl;

    std::cout << "        Scintillator size: ";
    for (auto it : value.detector.geometry.scint_size) {
        std::cout << it << " ";
    }
    std::cout << "" << std::endl;

    std::cout << "        Scintillator position: ";
    for (auto it : value.detector.geometry.scint_pos) {
        std::cout << it << " ";
    }
    std::cout << "" << std::endl;

    std::cout << "    Optics: " << std::endl;
    std::cout << "        Light yield: " << value.detector.optics.light_yield << std::endl;
    std::cout << "        Refractive index: " << value.detector.optics.rindex << std::endl;
    std::cout << "        Decay time: " << value.detector.optics.decay << std::endl;
    std::cout << "        Absorption length: " << value.detector.optics.abs_length << std::endl;
    std::cout << "        Birks constant: " << value.detector.optics.birks << std::endl;
    std::cout << "        Sigma_alpha: " << value.detector.optics.sigma_alpha << std::endl;

    std::cout << "" << std::endl;    
    std::cout << "--------------------------------------------------------------------" << std::endl;
    std::cout << "" << std::endl;

    // --------
    // Particle
    // --------

    std::cout << "Particle gun:" << std::endl;
    std::cout << "    Particle: " << value.particle_gun.particle << std::endl;

    std::cout << "    Gun position: ";
    for (auto it : value.particle_gun.gun_position) {
        std::cout << it << " ";
    }
    std::cout << "" << std::endl;

    std::cout << "    Momentum: " << value.particle_gun.momentum << std::endl;

    std::cout << "    Momentum direction: ";
    for (auto it : value.particle_gun.mom_direction) {
        std::cout << it << " ";
    }
    std::cout << "" << std::endl;

    std::cout << "" << std::endl;    
    std::cout << "--------------------------------------------------------------------" << std::endl;
    std::cout << "" << std::endl;

    // ---------
    // Operation
    // ---------

    std::cout << "Photon map:" << std::endl;
    std::cout << "    Output file: " << value.operation.photon_map.output << std::endl;
    std::cout << "    Max bounces: " << value.operation.photon_map.max_bounces << std::endl;
    std::cout << "    Bins: " << value.operation.photon_map.bins << std::endl;

    std::cout << "" << std::endl;
    std::cout << "End of Verbose" << std::endl;
    std::cout << "" << std::endl;
}
