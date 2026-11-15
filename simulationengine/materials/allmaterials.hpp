#pragma once
#include <simulationengine/core/materialcontroller.hpp>
#include <simulationengine/core/materialregistry.hpp>

namespace stockmaterials
{
    MaterialController &space();
    MaterialController &sand();
    MaterialController &plus_100k();
    MaterialController &minus_100k();
    MaterialController &water();
    MaterialController &ice();
    MaterialController &steam();
    MaterialController &tap();
    MaterialController &unbreakable_wall();
    MaterialController &black_hole();
    MaterialController &propane();
    MaterialController &fire();
    MaterialController &pure_glass();
    MaterialController &lava();
    MaterialController &absorbent();
    MaterialController &aerogel();
    MaterialController &dry_ice();
    MaterialController &dynamite();
    MaterialController &langton_ant();
    MaterialController &acid();
    MaterialController &uranium();
}

namespace utilitymaterials
{
    MaterialController &fox_tail_no2();
    MaterialController &nuclear_neutron();
}

inline void register_all_materials(MaterialRegistry &registry)
{
    registry.register_controllers(std::to_array<MaterialRegistry::MaterialKeyValue>({
        {"Space",               &stockmaterials::space()},
        {"Sand",                &stockmaterials::sand()},
        {"+100 K",              &stockmaterials::plus_100k()},
        {"-100 K",              &stockmaterials::minus_100k()},
        {"Water",               &stockmaterials::water()},
        {"Ice",                 &stockmaterials::ice()},
        {"Steam",               &stockmaterials::steam()},
        {"Tap",                 &stockmaterials::tap()},
        {"Unbreakable Wall",    &stockmaterials::unbreakable_wall()},
        {"Black Hole",          &stockmaterials::black_hole()},
        {"Propane",             &stockmaterials::propane()},
        {"Fire",                &stockmaterials::fire()},
        {"Glass",               &stockmaterials::pure_glass()},
        {"Lava",                &stockmaterials::lava()},
        {"Absorbent",           &stockmaterials::absorbent()},
        {"Aerogel",             &stockmaterials::aerogel()},
        {"Dry Ice",             &stockmaterials::dry_ice()},
        {"Dynamite",            &stockmaterials::dynamite()},
        {"Langton's Ant",       &stockmaterials::langton_ant()},
        {"Acid",                &stockmaterials::acid()},
        {"Uranium",             &stockmaterials::uranium()},
        {"--fox-tail-NO2",      &utilitymaterials::fox_tail_no2()},
        {"--nuclear-neutron",   &utilitymaterials::nuclear_neutron()},
    }));
}
