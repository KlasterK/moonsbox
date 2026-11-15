#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/elementwise.hpp>
#include <simulationengine/algorithms/fastprng.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class BlackHole : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.f;
        map.thermal_conductivities(x, y) = 0.f;
        map.colors(x, y) = 0x1F1F1FFF;
        map.tags(x, y) = MtlTag::Solid;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
        map.material_indices(x, y) = m_idx;
    }

    void dynamic_update_point(GameMap &map, size_t x, size_t y) override
    {
        for(auto [dx, dy] : VonNeumannDeltas)
        {
            if(map.in_bounds(x+dx, y+dy) && ~map.tags(x+dx, y+dy) & MtlTag::Solid)
            {
                m_space->init_point(map, x+dx, y+dy);
                m_space->play_place_sound();
            }
        }
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_idx = idx;
        m_space = &registry.controller_by_name("Space");
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return ~map.tags(x, y) & MtlTag::Unbreakable;
    }

private:
    MaterialIndexType m_idx{};
    MaterialController *m_space{};
};

MaterialController &stockmaterials::black_hole()
{
    static BlackHole black_hole;
    return black_hole;
}
