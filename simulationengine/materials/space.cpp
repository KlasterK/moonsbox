#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Space : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.01f;
        map.thermal_conductivities(x, y) = 1.f;
        map.colors(x, y) = 0x00000000;
        map.tags(x, y) = MtlTag::Space;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
        map.material_indices(x, y) = m_idx;
    }

    void on_register_finish(MaterialRegistry &, MaterialIndexType idx) override
    {
        m_idx = idx;
    }

private:
    MaterialIndexType m_idx{};
};

MaterialController &stockmaterials::space()
{
    static Space space;
    return space;
}
