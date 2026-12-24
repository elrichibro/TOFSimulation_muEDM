#include "PMDetectorConstruction.hh"

#include "G4OpticalSurface.hh"
#include "G4LogicalBorderSurface.hh"

#include "G4SubtractionSolid.hh"

#include "G4VisAttributes.hh"

// Constructor
PMDetectorConstruction::PMDetectorConstruction(const config_cfg& cfg) : fConfig_cfg(cfg) {}

// Destructor
PMDetectorConstruction::~PMDetectorConstruction() {}

void PMDetectorConstruction::ConstructLightGuide(G4LogicalVolume* logicWorld, G4VPhysicalVolume* physWorld, const std::vector<G4double>& energy) {

    G4NistManager* nist = G4NistManager::Instance();

    const scintillator_cfg& scint = fConfig_cfg.detector.scintillator;
    const glue_cfg& glue = fConfig_cfg.detector.glue;
    const light_guide_cfg& lg = fConfig_cfg.detector.light_guide;

    // --------
    // MATERIAL
    // --------

    G4Material* pmmaMat = nist->FindOrBuildMaterial("G4_PLEXIGLASS");
    G4Material* glueMat = nist->BuildMaterialWithNewDensity("Glue", "G4_PLEXIGLASS", 1.17*g/cm3);

    // ----------------
    // OPTIC PROPERTIES
    // ----------------

    // ----
    // GLUE
    // ----

    // Prese da un articolo CERN BC-600
    std::vector<G4double> absGlue = {19.0*mm, 18.6*mm, 18.2*mm, 17.8*mm, 17.4*mm, 17.0*mm, 16.5*mm, 16.0*mm, 15.5*mm, 15.0*mm, 14.5*mm,
    14.0*mm, 13.3*mm, 12.5*mm, 11.8*mm, 11.0*mm};

    std::vector<G4double> rindexGlue(energy.size(), glue.rindex);

    G4MaterialPropertiesTable* glueMatPropTab = new G4MaterialPropertiesTable();
    
    glueMatPropTab->AddProperty("RINDEX", energy, rindexGlue);
    glueMatPropTab->AddProperty("ABSLENGTH", energy, absGlue);
    glueMat->SetMaterialPropertiesTable(glueMatPropTab);

    // -----------
    // LIGHT GUIDE
    // -----------

    std::vector<G4double> rindexPmma(energy.size(), lg.rindex);
    std::vector<G4double> absPmma(energy.size(), lg.abs_length * mm);

    G4MaterialPropertiesTable* pmmaMatPropTab = new G4MaterialPropertiesTable();
    pmmaMatPropTab->AddProperty("RINDEX", energy, rindexPmma);
    pmmaMatPropTab->AddProperty("ABSLENGTH", energy, absPmma);
    pmmaMat->SetMaterialPropertiesTable(pmmaMatPropTab);

    // ----------
    // DIMENSIONS
    // ----------

    // Scintillator
    G4double scint_x = scint.size[0] * mm;
    G4double scint_y = scint.size[1] * mm;
    G4double scint_z = scint.size[2] * mm;

    G4ThreeVector scint_pos = {scint.pos[0]*mm, scint.pos[1]*mm, scint.pos[2]*mm};

    // Length Dimensions
    G4double thick_glue = glue.thickness * mm;
    G4double overlap = lg.overlap * mm;
    G4double gap = lg.gap * mm;
    G4double wall = lg.wall * mm;
    G4double height = lg.height * mm;
    G4double border = lg.border * mm;

    G4double int_hole_x = scint_x - 2.0 * overlap;
    G4double int_hole_y = scint_y - 2.0 * overlap;

    G4double box1_x = scint_x + 2.0 * gap;
    G4double box1_y = scint_y + 2.0 * gap;
    G4double box1_z = scint_z + thick_glue;
    
    G4double box2_x = box1_x + 2.0 * wall;
    G4double box2_y = box1_y + 2.0 * wall;

    G4double box1_z_extension = thick_glue + scint_z + border;

    // Add dimension controls

    // -----
    // SOLID
    // -----

    // ----
    // Glue
    // ----

    G4VSolid* solidGlue = nullptr;
    G4double z_glue = 0.0;

    if (gap > 0.) {
        G4Box* glueFull = new G4Box("glueFull", box1_x/2, box1_y/2, box1_z/2);
        G4Box* glueHole = new G4Box("glueHole", int_hole_x/2, int_hole_y/2, box1_z/2 + 1.0 * mm);
        G4Box* glueScint = new G4Box("glueScint", scint_x/2, scint_y/2, scint_z);

        G4SubtractionSolid* glue_minus_hole = new G4SubtractionSolid("glue_minus_hole", glueFull, glueHole);
        solidGlue = new G4SubtractionSolid("solidGlue", glue_minus_hole, glueScint, nullptr, G4ThreeVector(0., 0., box1_z/2));

        z_glue = scint_z/2 - box1_z/2;
    } else {
        G4Box* glueFull = new G4Box("glueFull", scint_x/2, scint_y/2, thick_glue/2);
        G4Box* glueHole = new G4Box("glueHole", int_hole_x/2, int_hole_y/2, thick_glue/2 + 1.0 * mm);

        solidGlue = new G4SubtractionSolid("solidGlue", glueFull, glueHole);

        z_glue = -scint_z/2 -thick_glue/2;
    }

    // Light guide: outer box - through hole - pocket
    G4Box* lightAll = new G4Box("lightAll", box2_x/2, box2_y/2, height/2);
    G4Box* lightHole = new G4Box("lightHole", int_hole_x/2, int_hole_y/2, height/2 + 1.0 * mm);
    G4Box* lightRest = new G4Box("lightRest", box1_x/2, box1_y/2, box1_z_extension);

    G4SubtractionSolid* light_minus_hole = new G4SubtractionSolid("light_minus_hole", lightAll, lightHole);
    
    G4SubtractionSolid* solidLightGuide = new G4SubtractionSolid("solidLightGuide", light_minus_hole, lightRest, nullptr, 
        G4ThreeVector(0., 0., height/2));

    
    // ---------
    // Placement
    // ---------
    
    G4ThreeVector glue_pos = scint_pos + G4ThreeVector(0., 0., z_glue);
    G4ThreeVector light_pos = scint_pos + G4ThreeVector(0., 0., scint_z/2 + border - height/2);

    // ---------------------------------------------
    // TODO: logical volumes, placements, surface
    // ---------------------------------------------

    G4LogicalVolume* logicGlue = new G4LogicalVolume(solidGlue, glueMat, "logicGlue");
    G4VPhysicalVolume* physGlue = new G4PVPlacement(nullptr, glue_pos, logicGlue, "physGlue", logicWorld, false, 2, true);

    G4VisAttributes* glueVis = new G4VisAttributes(G4Colour(0.5, 0.5, 0.5, 0.8));
    logicGlue->SetVisAttributes(glueVis);

    G4LogicalVolume* logicLightGuide = new G4LogicalVolume(solidLightGuide, pmmaMat, "logicLightGuide");
    G4VPhysicalVolume* physLightGuide = new G4PVPlacement(nullptr, light_pos, logicLightGuide, "physLightGuide", logicWorld, false, 3, true);

    logicLightGuide->SetVisAttributes(G4VisAttributes(G4Colour(0.6, 0.8, 1.0, 0.3)));

    // -----------------
    // LightGuide OPTICS
    // -----------------

    G4OpticalSurface* lightGuideSurface = new G4OpticalSurface("LightGuideSurface");
    
    lightGuideSurface->SetType(dielectric_dielectric);
    lightGuideSurface->SetModel(unified);
    lightGuideSurface->SetFinish(ground);
    lightGuideSurface->SetSigmaAlpha(lg.sigma_alpha * deg);

    std::vector<G4double> lobe(energy.size(), 1.);
    
    G4MaterialPropertiesTable* lightGuideSurfMPT = new G4MaterialPropertiesTable();
    lightGuideSurfMPT->AddProperty("SPECULARLOBECONSTANT", energy, lobe);
    lightGuideSurface->SetMaterialPropertiesTable(lightGuideSurfMPT);

    new G4LogicalBorderSurface("LightGuideToWorld", physLightGuide, physWorld, lightGuideSurface);

}


// Defining Construct method
G4VPhysicalVolume* PMDetectorConstruction::Construct() {
    G4bool checkOverlaps = true;

    G4NistManager* nist  = G4NistManager::Instance();

    const world_cfg& world = fConfig_cfg.detector.world;
    const scintillator_cfg& scint = fConfig_cfg.detector.scintillator;

    // --------
    // MATERIAL
    // --------

    G4Material* worldMat = nist->FindOrBuildMaterial("G4_AIR");
    G4Material* scintMat = nist->FindOrBuildMaterial("G4_PLASTIC_SC_VINYLTOLUENE");

    scintMat->GetIonisation()->SetBirksConstant(scint.birks*mm/MeV);

    // ----------------
    // OPTIC PROPERTIES
    // ----------------

    std::vector<G4double> energy = {2.480*eV, 2.530*eV, 2.583*eV, 2.638*eV, 2.695*eV, 2.755*eV, 2.786*eV, 2.818*eV, 2.850*eV, 2.883*eV, 2.917*eV, 2.952*eV,
    2.988*eV, 3.024*eV, 3.061*eV, 3.100*eV};

    std::vector<G4double> emission = { 0.11, 0.15, 0.20, 0.24, 0.34, 0.55, 0.66, 0.70, 0.72, 0.80, 1.00, 0.90, 0.65, 0.20, 0.11, 0.05 };

    std::vector<G4double> rindex (energy.size(), scint.rindex);
    std::vector<G4double> absLen (energy.size(), scint.abs_length*mm);
    std::vector<G4double> rindexAir(energy.size(), 1.0);

    G4MaterialPropertiesTable* scintMatPropTab = new G4MaterialPropertiesTable();
    scintMatPropTab->AddProperty("RINDEX", energy, rindex);
    scintMatPropTab->AddProperty("SCINTILLATIONCOMPONENT1", energy, emission);
    scintMatPropTab->AddProperty("ABSLENGTH", energy, absLen);
    scintMatPropTab->AddConstProperty("SCINTILLATIONYIELD", scint.light_yield/MeV);
    scintMatPropTab->AddConstProperty("RESOLUTIONSCALE", 1.0);
    scintMatPropTab->AddConstProperty("SCINTILLATIONRISETIME1", scint.rise * ns);
    scintMatPropTab->AddConstProperty("SCINTILLATIONTIMECONSTANT1", scint.decay * ns);

    // SETTING PROPERTIES
    scintMat->SetMaterialPropertiesTable(scintMatPropTab);

    // -----------------------
    // WORLD OPTICS PROPERTIES
    // -----------------------

    G4MaterialPropertiesTable* worldMatPropTab = new G4MaterialPropertiesTable();
    worldMatPropTab->AddProperty("RINDEX", energy, rindexAir);

    // SETTING PROPERTIES
    worldMat->SetMaterialPropertiesTable(worldMatPropTab);


    // ----------
    // DIMENSIONS
    // ----------

    G4double xWorld = (world.size[0]/2) * mm;
    G4double yWorld = (world.size[1]/2) * mm;
    G4double zWorld = (world.size[2]/2) * mm;

    // Definition of the World -> SOLID -> LOGICAL -> PHYSICAL
    G4Box* solidWorld = new G4Box("solidWorld", xWorld, yWorld, zWorld);
    G4LogicalVolume* logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicalWorld");
    G4VPhysicalVolume* physWorld = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicWorld, "physWorld", 0, false, 0, checkOverlaps);

    // Scintillator dimensions
    G4double Scintillator_xSize = (scint.size[0]/2) * mm;
    G4double Scintillator_ySize = (scint.size[1]/2) * mm;
    G4double Scintillator_zSize = (scint.size[2]/2) * mm;

    G4ThreeVector scint_pos = {scint.pos[0] * mm, scint.pos[1] * mm, scint.pos[2] * mm};

    G4Box* solidScintillator = new G4Box("solidScintillator", Scintillator_xSize, Scintillator_ySize, Scintillator_zSize);
    logicScintillator = new G4LogicalVolume(solidScintillator, scintMat, "logicScintillator");
    G4VPhysicalVolume* physScintillator = new G4PVPlacement(0, scint_pos, logicScintillator, "physScintillator", logicWorld, false, 1, checkOverlaps);
    
    G4VisAttributes* scintVis = new G4VisAttributes(G4Colour(0.0, 1.0, 0.0, 0.6));
    scintVis->SetForceSolid(true);
    logicScintillator->SetVisAttributes(scintVis);

    G4OpticalSurface* scintSurface = new G4OpticalSurface("ScintSurface");
    // Scintillator - air
    scintSurface->SetType(dielectric_dielectric);
    scintSurface->SetModel(unified);
    scintSurface->SetFinish(ground);
    scintSurface->SetSigmaAlpha(scint.sigma_alpha * deg);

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
    
    if (fConfig_cfg.general.mode == operation_mode_t::photon_map_LightGuide) {
        ConstructLightGuide(logicWorld, physWorld, energy);
    }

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