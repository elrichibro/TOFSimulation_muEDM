#ifndef CONFIGURE_HH
#define CONFIGURE_HH

#include <string>
#include <vector>

// ----------------------------
// General Configuration struct
// ----------------------------

/// @brief Stores general setup status
struct general_cfg {
    /// @brief Program operation mode
    std::string operation_mode = "";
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

struct geometry_cfg {
    std::vector<double> world_size;
    std::vector<double> world_pos;
    std::vector<double> scint_size;
    std::vector<double> scint_pos;
};

struct optics_cfg {
    int light_yield = 100;
    double rindex = 1;
    double decay = 1;
    double abs_length = 100;
    double birks = 0.1;
    double sigma_alpha = 0;
};

struct detector_cfg {
    geometry_cfg geometry;
    optics_cfg optics;
};

// ------------
// Particle gun
// ------------

struct particle_cfg {
    std::string particle = "";
    std::vector<double> gun_position;
    double momentum = 0;
    std::vector<double> mom_direction;
};

// ---------------
// Operation modes
// ---------------

struct photon_map_cfg {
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