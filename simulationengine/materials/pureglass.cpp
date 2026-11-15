#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class PureGlass : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.5f;
        map.thermal_conductivities(x, y) = 0.05f;
        map.tags(x, y) = MtlTag::Solid;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
        map.material_indices(x, y) = m_idx;
    }

    void static_update_point(GameMap &map, size_t x, size_t y) override
    {
        auto temp = static_cast<int32_t>(map.temps(x, y));

        map.colors(x, y) = rgba8888(
            map_clamp(temp, 400, 1773, 0x53, 0xFF),
            map_clamp(temp, 400, 1773, 0xD4, 0xAA),
            map_clamp(temp, 400, 1773, 0x98, 0x00),
            map_clamp(temp, 400, 1773, 0x37, 0x85)
        );

        if(temp > 1773)
        {
            map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Liquid;
            map.tags(x, y) = MtlTag::Liquid;
        }
        else
        {
            map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
            map.tags(x, y) = MtlTag::Solid;
        }
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return ~map.tags(x, y) & MtlTag::Unbreakable;
    }

    void on_register_finish(MaterialRegistry &, MaterialIndexType idx) override
    {
        m_idx = idx;
    }

private:
    MaterialIndexType m_idx{};
};

MaterialController &stockmaterials::pure_glass()
{
    static PureGlass pure_glass;
    return pure_glass;
}
