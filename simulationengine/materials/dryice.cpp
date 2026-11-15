#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/elementwise.hpp>
#include <simulationengine/algorithms/fastprng.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class DryIce : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        int32_t random_value = fastprng::get_u8();
        map.colors(x, y) = rgba8888(
            map_clamp(random_value, 0, 255, 0xDB, 0xC2),
            map_clamp(random_value, 0, 255, 0xE2, 0xD9),
            map_clamp(random_value, 0, 255, 0xEE, 0xDF)
        );
        map.temps(x, y) = 175.f;
        map.heat_capacities(x, y) = 0.95f;
        map.thermal_conductivities(x, y) = 1.f;
        map.tags(x, y) = MtlTag::Bulk;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Sand;
        map.material_indices(x, y) = m_idx;
    }

    inline void static_update_point(GameMap &map, size_t x, size_t y) override
    {
        auto temp = static_cast<int32_t>(map.temps(x, y));
        if(temp > 250)
        {
            m_space->init_point(map, x, y);
        }
        else if(temp > 195)
        {
            map.tags(x, y) = MtlTag::Gas;
            map.physical_behaviors(x, y) = MaterialPhysicalBehavior::HeavyGas;
        }
        else
        {
            map.tags(x, y) = MtlTag::Bulk;
            map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Sand;
        }

        uint32_t &color = map.colors(x, y);
        color &= 0xFFFFFF00;
        color |= map_clamp(temp, 175, 250, 0xFF, 0x00);
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return map.tags(x, y) & (MtlTag::Space | MtlTag::Movable);
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_idx = idx;
        m_space = &registry.controller_by_name("Space");
    }

private:
    MaterialIndexType m_idx{};
    MaterialController *m_space{};
};

MaterialController &stockmaterials::dry_ice()
{
    static DryIce dry_ice;
    return dry_ice;
}
