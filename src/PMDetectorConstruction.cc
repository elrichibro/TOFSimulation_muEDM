#include "PMDetectorConstruction.hh"

#include "G4OpticalSurface.hh"
#include "G4LogicalBorderSurface.hh"

// Constructor
PMDetectorConstruction::PMDetectorConstruction(const detector_cfg& detector) : fDetector_cfg(detector) {}

// Destructor
PMDetectorConstruction::~PMDetectorConstruction() {}

// Defining Construct method
G4VPhysicalVolume* PMDetectorConstruction::Construct() {
    G4bool checkOverlaps = true;

    G4NistManager* nist  = G4NistManager::Instance();

    const optics_cfg& opt = fDetector_cfg.optics;
    // --------
    // MATERIAL
    // --------

    G4Material* worldMat = nist->FindOrBuildMaterial("G4_AIR");
    G4Material* scintMat = nist->FindOrBuildMaterial("G4_PLASTIC_SC_VINYLTOLUENE");

    scintMat->GetIonisation()->SetBirksConstant(opt.birks*mm/MeV);

    // ----------------
    // OPTIC PROPERTIES
    // ----------------

    std::vector<G4double> energy = {2.480*eV, 2.530*eV, 2.583*eV, 2.638*eV, 2.695*eV, 2.755*eV, 2.786*eV, 2.818*eV, 2.850*eV, 2.883*eV, 2.917*eV, 2.952*eV,
    2.988*eV, 3.024*eV, 3.061*eV, 3.100*eV};

    std::vector<G4double> emission = { 0.11, 0.15, 0.20, 0.24, 0.34, 0.55, 0.66, 0.70, 0.72, 0.80, 1.00, 0.90, 0.65, 0.20, 0.11, 0.05 };

    std::vector<G4double> rindex (energy.size(), opt.rindex);
    std::vector<G4double> absLen (energy.size(), opt.abs_length*mm);
    std::vector<G4double> rindexAir(energy.size(), 1.0);

    G4MaterialPropertiesTable* scintMatPropTab = new G4MaterialPropertiesTable();
    scintMatPropTab->AddProperty("RINDEX", energy, rindex);
    scintMatPropTab->AddProperty("SCINTILLATIONCOMPONENT1", energy, emission);
    scintMatPropTab->AddProperty("ABSLENGTH", energy, absLen);
    scintMatPropTab->AddConstProperty("SCINTILLATIONYIELD", opt.light_yield/MeV);
    scintMatPropTab->AddConstProperty("RESOLUTIONSCALE", 1.0);
    scintMatPropTab->AddConstProperty("SCINTILLATIONTIMECONSTANT1", opt.decay*ns);

    // SETTING PROPERTIES
    scintMat->SetMaterialPropertiesTable(scintMatPropTab);

    // -----------------------
    // WORLD OPTICS PROPERTIES
    // -----------------------

    G4MaterialPropertiesTable* worldMatPropTab = new G4MaterialPropertiesTable();
    worldMatPropTab->AddProperty("RINDEX", energy, rindexAir);

    // SETTING PROPERTIES
    worldMat->SetMaterialPropertiesTable(worldMatPropTab);

    const geometry_cfg&  geo = fDetector_cfg.geometry;

    // ----------
    // DIMENSIONS
    // ----------

    G4double xWorld = (geo.world_size[0]/2) * mm;
    G4double yWorld = (geo.world_size[1]/2) * mm;
    G4double zWorld = (geo.world_size[2]/2) * mm;

    G4ThreeVector world_pos = {geo.world_pos[0], geo.world_pos[1], geo.world_pos[2]};

    // Definition of the World -> SOLID -> LOGICAL -> PHYSICAL
    G4Box* solidWorld = new G4Box("solidWorld", xWorld, yWorld, zWorld);
    G4LogicalVolume* logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicalWorld");
    G4VPhysicalVolume* physWorld = new G4PVPlacement(0, world_pos, logicWorld, "physWorld", 0, false, 0, checkOverlaps);

    // Scintillator dimensions
    G4double Scintillator_xSize = (geo.scint_size[0]/2) * mm;
    G4double Scintillator_ySize = (geo.scint_size[1]/2) * mm;
    G4double Scintillator_zSize = (geo.scint_size[2]/2) * mm;

    G4ThreeVector scint_pos = {geo.scint_pos[0], geo.scint_pos[1], geo.scint_pos[2]};

    G4Box* solidScintillator = new G4Box("solidScintillator", Scintillator_xSize, Scintillator_ySize, Scintillator_zSize);
    logicScintillator = new G4LogicalVolume(solidScintillator, scintMat, "logicScintillator");
    G4VPhysicalVolume* physScintillator = new G4PVPlacement(0, scint_pos, logicScintillator, "physScintillator", logicWorld, false, 1, checkOverlaps);
    
    G4OpticalSurface* scintSurface = new G4OpticalSurface("ScintSurface");
    // Scintillator - air
    scintSurface->SetType(dielectric_dielectric);
    scintSurface->SetModel(unified);
    scintSurface->SetFinish(ground);
    scintSurface->SetSigmaAlpha(opt.sigma_alpha*deg);

    std::vector<G4double> lobe(energy.size(), 1.);

    G4MaterialPropertiesTable* surfMPT = new G4MaterialPropertiesTable();
    surfMPT->AddProperty("SPECULARLOBECONSTANT", energy, lobe);
    scintSurface->SetMaterialPropertiesTable(surfMPT);

    new G4LogicalBorderSurface("ScintToWorld", physScintillator, physWorld, scintSurface);


    /*
    // SiPM dimensions
    G4double SiPM_xSize = 0.65 * mm;
    G4double SiPM_ySize = 0.65 * mm;
    G4double SiPM_zSize = 25.0 * um;

    G4Box* solidSiPM = new G4Box("solidSiPM", SiPM_xSize, SiPM_ySize, SiPM_zSize);
    logicSiPM = new G4LogicalVolume(solidSiPM, scintMat, "logicSiPM");
    G4VPhysicalVolume* physSiPM = new G4PVPlacement(0, G4ThreeVector(6.0*mm, 6.0*mm, 50.0*um), logicSiPM, "physSiPM", logicWorld, false, 2, true);
    */
    
    // Returns the pointer to the Physical world object
    return physWorld;
}

void PMDetectorConstruction::ConstructSDandField() {
    /*
    PMSensitiveDetector *sensDet = new PMSensitiveDetector("SensitveDetector");
    
    logicScintillator->SetSensitiveDetector(sensDet);
    logicSiPM->SetSensitiveDetector(sensDet);

    G4SDManager::GetSDMpointer()->AddNewDetector(sensDet);
    */
}