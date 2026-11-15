#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Lava : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 1200.f;
        map.heat_capacities(x, y) = 0.8f;
        map.thermal_conductivities(x, y) = 0.5f;
        map.tags(x, y) = MtlTag::Liquid;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Liquid;
        map.material_indices(x, y) = m_idx;
    }

    void static_update_point(GameMap &map, size_t x, size_t y) override
    {
        auto temp = static_cast<int32_t>(map.temps(x, y));
        if(temp > 800)
        {
            map.colors(x, y) = rgba8888(
                255,
                map_clamp(temp, 800, 1200, 0x00, 0xFF),
                0
            );
            map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Liquid;
            map.tags(x, y) = MtlTag::Liquid;
        }
        else
        {
            map.colors(x, y) = rgba8888(
                map_clamp(temp, 400, 800, 0x44, 0xFF),
                0,
                0
            );
            map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
            map.tags(x, y) = MtlTag::Solid;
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
    }

    inline void play_place_sound() override
    {
        m_registry->get_play_sound_callback()("material.Lava", std::nullopt, false);
    }

private:
    MaterialRegistry *m_registry{};
    MaterialIndexType m_idx{};
};

MaterialController &stockmaterials::lava()
{
    static Lava lava;
    return lava;
}
