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
            if(value.general.operation_mode == "photon_map_base") {
                value.general.mode = operation_mode_t::photon_map_base;
            } else if(value.general.operation_mode == "photon_map_LightGuide") {
                value.general.mode = operation_mode_t::photon_map_LightGuide;
            } else if(value.general.operation_mode == "SiPM") {
                value.general.mode = operation_mode_t::SiPM;
            } else {
                std::cout << "Unknown operation mode: " << value.general.operation_mode << ", pls retry..." << std::endl;
                return -1;
            }
            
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
            const auto& world = json_obj["detector"].at("world");

            value.detector.world.size = world.at("size").get<std::vector<double>>();

            const auto& scint = json_obj["detector"].at("scintillator");
            value.detector.scintillator.size = scint.at("size").get<std::vector<double>>();
            value.detector.scintillator.pos = scint.at("pos").get<std::vector<double>>();
            value.detector.scintillator.light_yield = scint.at("light_yield").get<double>();
            value.detector.scintillator.rindex = scint.at("rindex").get<double>();
            value.detector.scintillator.rise = scint.at("rise").get<double>();
            value.detector.scintillator.decay = scint.at("decay").get<double>();
            value.detector.scintillator.abs_length = scint.at("abs_length").get<double>();
            value.detector.scintillator.birks = scint.at("birks").get<double>();
            value.detector.scintillator.sigma_alpha = scint.at("sigma_alpha").get<double>();

            const auto& glue = json_obj["detector"].at("glue");
            value.detector.glue.rindex = glue.at("rindex").get<double>();
            value.detector.glue.thickness = glue.at("thickness").get<double>();

            const auto& light = json_obj["detector"].at("light_guide");
            value.detector.light_guide.overlap = light.at("overlap").get<double>();
            value.detector.light_guide.gap = light.at("gap").get<double>();
            value.detector.light_guide.wall = light.at("wall").get<double>();
            value.detector.light_guide.height = light.at("height").get<double>();
            value.detector.light_guide.border = light.at("border").get<double>();
            value.detector.light_guide.rindex = light.at("rindex").get<double>();
            value.detector.light_guide.abs_length = light.at("abs_length").get<double>();
            value.detector.light_guide.sigma_alpha = light.at("sigma_alpha").get<double>();
        }

        if(json_obj.contains("particle_gun")) {
            const auto& j = json_obj["particle_gun"];

            value.particle_gun.particle = j.at("particle").get<std::string>();
            
            value.particle_gun.gun.gun_position = j["gun"].at("gun_position").get<std::vector<double>>();
            value.particle_gun.gun.sigma_x = j["gun"].at("sigma_x").get<double>();
            value.particle_gun.gun.sigma_y = j["gun"].at("sigma_y").get<double>();

            value.particle_gun.momentum.central_val = j["momentum"].at("central_val").get<double>();
            value.particle_gun.momentum.sigma_mom = j["momentum"].at("sigma_mom").get<double>();
            value.particle_gun.momentum.mom_direction = j["momentum"].at("mom_direction").get<std::vector<double>>();
            value.particle_gun.momentum.sigma_theta = j["momentum"].at("sigma_theta").get<double>();
        }

        if(json_obj.contains("operation")) {
            const auto& pm = json_obj["operation"].at("photon_map");

            value.operation.photon_map.first_hit = pm.at("first_hit").get<bool>();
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

    std::cout << "    World: " << std::endl;

    std::cout << "        Size: ";
    for (auto it : value.detector.world.size) {
        std::cout << it << " ";
    }
    std::cout << "" << std::endl;

    std::cout << "    Scintillator:" << std::endl;

    std::cout << "        Size: ";
    for (auto it : value.detector.scintillator.size) {
        std::cout << it << " ";
    }
    std::cout << "" << std::endl;

    std::cout << "        Position: ";
    for (auto it : value.detector.scintillator.pos) {
        std::cout << it << " ";
    }
    std::cout << "" << std::endl;

    std::cout << "        Light yield: " << value.detector.scintillator.light_yield << std::endl;
    std::cout << "        Refractive index: " << value.detector.scintillator.rindex << std::endl;
    std::cout << "        Rise time: " << value.detector.scintillator.rise << std::endl;
    std::cout << "        Decay time: " << value.detector.scintillator.decay << std::endl;
    std::cout << "        Absorption length: " << value.detector.scintillator.abs_length << std::endl;
    std::cout << "        Birks constant: " << value.detector.scintillator.birks << std::endl;
    std::cout << "        Sigma_alpha: " << value.detector.scintillator.sigma_alpha << std::endl;

    std::cout << "    Glue:" << std::endl;
    std::cout << "        Refractive index: " << value.detector.glue.rindex << std::endl;
    std::cout << "        Thickness: " << value.detector.glue.thickness << std::endl;

    std::cout << "    Light guide:" << std::endl;
    std::cout << "        Overlap: " << value.detector.light_guide.overlap << std::endl;
    std::cout << "        Gap: " << value.detector.light_guide.gap << std::endl;
    std::cout << "        Wall: " << value.detector.light_guide.wall << std::endl;
    std::cout << "        Height: " << value.detector.light_guide.height << std::endl;
    std::cout << "        Border: " << value.detector.light_guide.border << std::endl;
    std::cout << "        Refractive index: " << value.detector.light_guide.rindex << std::endl;
    std::cout << "        Absorption length: " << value.detector.light_guide.abs_length << std::endl;
    std::cout << "        Sigma_alpha: " << value.detector.light_guide.sigma_alpha << std::endl;


    std::cout << "" << std::endl;    
    std::cout << "--------------------------------------------------------------------" << std::endl;
    std::cout << "" << std::endl;

    // --------
    // Particle
    // --------

    std::cout << "Particle gun:" << std::endl;
    std::cout << "    Particle: " << value.particle_gun.particle << std::endl;

    std::cout << "    Gun parameters:" << std::endl;
    std::cout << "        Gun position: ";
    for (auto it : value.particle_gun.gun.gun_position) {
        std::cout << it << " ";
    }
    std::cout << "" << std::endl;

    std::cout << "        Sigma X: " << value.particle_gun.gun.sigma_x << std::endl;
    std::cout << "        Sigma Y: " << value.particle_gun.gun.sigma_y << std::endl;

    std::cout << "    Momentum parameters:" << std::endl;
    std::cout << "        Momentum value: " << value.particle_gun.momentum.central_val << std::endl;
    std::cout << "        Momentum spread: " << value.particle_gun.momentum.sigma_mom << std::endl;
    std::cout << "        Momentum direction: ";
    for (auto it : value.particle_gun.momentum.mom_direction) {
        std::cout << it << " ";
    }
    std::cout << "" << std::endl;
    std::cout << "        Theta spread: " << value.particle_gun.momentum.sigma_theta << std::endl;

    std::cout << "" << std::endl;    
    std::cout << "--------------------------------------------------------------------" << std::endl;
    std::cout << "" << std::endl;

    // ---------
    // Operation
    // ---------

    std::cout << "Photon map:" << std::endl;
    std::cout << "    First hit option: " << value.operation.photon_map.first_hit << std::endl;
    std::cout << "    Output file: " << value.operation.photon_map.output << std::endl;
    std::cout << "    Max bounces: " << value.operation.photon_map.max_bounces << std::endl;
    std::cout << "    Bins: " << value.operation.photon_map.bins << std::endl;

    std::cout << "" << std::endl;
    std::cout << "End of Verbose" << std::endl;
    std::cout << "" << std::endl;
}
