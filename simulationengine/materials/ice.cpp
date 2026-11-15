#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Ice : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 220.f;
        map.heat_capacities(x, y) = 0.7f;
        map.thermal_conductivities(x, y) = 0.3f;
        map.colors(x, y) = 0x66C8E0B7;
        map.tags(x, y) = MtlTag::Solid;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
        map.material_indices(x, y) = m_idx;
    }

    void static_update_point(GameMap &map, size_t x, size_t y) override
    {
        if(float temp = map.temps(x, y); temp > 275.f)
        {
            m_water->init_point(map, x, y);
            map.temps(x, y) = temp;
            m_registry->get_play_sound_callback()("convert.Ice_melts", std::nullopt, false);
        }
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return ~map.tags(x, y) & MtlTag::Unbreakable;
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_registry = &registry;
        m_idx = idx;
        m_water = &registry.controller_by_name("Water");
    }

    void play_place_sound() override
    {
        m_registry->get_play_sound_callback()("material.Ice", std::nullopt, false);
    }

private:
    MaterialRegistry *m_registry{};
    MaterialIndexType m_idx{};
    MaterialController *m_water{};
};

MaterialController &stockmaterials::ice()
{
    static Ice ice;
    return ice;
}
