#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/fastprng.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Water : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.7f;
        map.thermal_conductivities(x, y) = 0.3f;
        map.colors(x, y) = 0x009599FF | fastprng::get_u64() % (0xBB - 0x95) * 0x10000;
        map.tags(x, y) = MtlTag::Liquid;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Liquid;
        map.material_indices(x, y) = m_idx;
    }

    void static_update_point(GameMap &map, size_t x, size_t y) override
    {
        float temp = map.temps(x, y);
        if(temp < 270.f)
        {
            m_ice->init_point(map, x, y);
            map.temps(x, y) = temp;
            m_registry->get_play_sound_callback()("convert.Water_freezes", std::nullopt, false);
        }
        else if(temp > 375.f)
        {
            m_steam->init_point(map, x, y);
            map.temps(x, y) = temp;
            m_registry->get_play_sound_callback()("convert.Water_evaporates", std::nullopt, false);
        }
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return map.tags(x, y) & MtlTag::Flowable;
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_registry = &registry;
        m_idx = idx;
        m_steam = &registry.controller_by_name("Steam");
        m_ice = &registry.controller_by_name("Ice");
    }

    void play_place_sound() override
    {
        m_registry->get_play_sound_callback()("material.Water", std::nullopt, false);
    }

private:
    MaterialRegistry *m_registry{};
    MaterialIndexType m_idx{};
    MaterialController *m_steam{}, *m_ice{};
};

MaterialController &stockmaterials::water()
{
    static Water water;
    return water;
}
