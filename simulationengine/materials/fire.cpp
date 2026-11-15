#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/fastprng.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Fire : public MaterialController
{
private:
    static constexpr size_t   StepsCount    = 20;
    static constexpr uint32_t MinTTLColor   = 0xFF000044;
    static constexpr uint32_t MaxTTLColor   = 0xFFFF00FF;
    static constexpr uint32_t ColorStep     = (0xFF - 0x00) / StepsCount * 0x10000 
                                            + (0xFF - 0x44) / StepsCount;

public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 1000.f;
        map.heat_capacities(x, y) = 1.f;
        map.thermal_conductivities(x, y) = 1.f;
        map.colors(x, y) = MaxTTLColor - ColorStep * (fastprng::get_u64() % StepsCount);
        map.tags(x, y) = MtlTag::Gas;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::LightGas;
        map.material_indices(x, y) = m_idx;
    }

    void dynamic_update_point(GameMap &map, size_t x, size_t y) override
    {
        map.colors(x, y) -= ColorStep;
        if(map.colors(x, y) <= MinTTLColor)
        {
            float old_temp = map.temps(x, y);
            m_space->init_point(map, x, y);
            map.temps(x, y) = old_temp;
        }
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_registry = &registry;
        m_idx = idx;
        m_space = &registry.controller_by_name("Space");
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return map.tags(x, y) & MtlTag::Space;
    }

    void play_place_sound() override
    {
        m_registry->get_play_sound_callback()("material.Fire", std::nullopt, false);
    }

private:
    MaterialRegistry *m_registry{};
    MaterialIndexType m_idx{};
    MaterialController *m_space{};
};

MaterialController &stockmaterials::fire()
{
    static Fire fire;
    return fire;
}
