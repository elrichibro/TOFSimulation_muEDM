#ifndef CONFIGURE_HH
#define CONFIGURE_HH

#include <string>
#include <vector>

// ----------------------------
// General Configuration struct
// ----------------------------

enum class operation_mode_t {
    photon_map_base,
    photon_map_LightGuide,
    SiPM
};

/// @brief Stores general setup status
struct general_cfg {
    /// @brief Program operation mode
    std::string operation_mode = "";
    operation_mode_t mode = operation_mode_t::photon_map_base;
    /// @brief General verbose flag
    int verbose = 0;
    /// @brief General visualization flag
    bool visualize = false;
};

// --------------
// Run parameters
// --------------

struct run_cfg {
    int threads = 0;
    int seed = 0;
    int n_events = 0;
};

// --------
// Detector
// --------

struct world_cfg {
    std::vector<double> size;
};

struct scintillator_cfg {
    std::vector<double> size;
    std::vector<double> pos;
    int light_yield = 100;
    double rindex = 1;
    double rise = 0;
    double decay = 1;
    double abs_length = 100;
    double birks = 0.1;
    double sigma_alpha = 0;
};

struct glue_cfg {
    double rindex = 1;
    double thickness = 0.1;
};

struct light_guide_cfg {
    double overlap = 0; 
    double gap = 0;
    double wall = 0;
    double height = 0;
    double border = 0;
    double rindex = 0;
    double abs_length = 0;
    double sigma_alpha = 0;
};

struct detector_cfg {
    world_cfg world;
    scintillator_cfg scintillator;
    glue_cfg glue;
    light_guide_cfg light_guide;
};

// ------------
// Particle gun
// ------------

struct gun_cfg {
    std::vector<double> gun_position;
    double sigma_x = 0;
    double sigma_y = 0;
};

struct momentum_cfg {
    double central_val = 0;
    double sigma_mom = 0;
    std::vector<double> mom_direction;
    double sigma_theta = 1;
};

struct particle_cfg {
    std::string particle = "";
    gun_cfg gun;
    momentum_cfg momentum;
};

// ---------------
// Operation modes
// ---------------

struct photon_map_cfg {
    bool first_hit = false;
    std::string output = "";
    int max_bounces = 0;
    int bins = 0;
};

struct operation_cfg {
    photon_map_cfg photon_map;
};


// --------------------
// Configuration struct
// --------------------

struct config_cfg {
    general_cfg general;
    run_cfg run;
    detector_cfg detector;
    particle_cfg particle_gun;
    operation_cfg operation;
};

// ------------------------------------------------------------------------------------------------------------------------------------

// -----------------------
// Configuration functions
// -----------------------

/// @brief Sets the json file information into the system struct.
/// @param value Reference to the configuration struct.
/// @param json_path Json file path.
/// @return Returns 0 on success, -1 on failure.
int Configure(config_cfg& value, const std::string& json_path);

/// @brief Prints on terminal the information contained in the configuration struct.
/// @param value Constant reference to the configuration struct.
void Verbose_config(const config_cfg& value);

#endif