#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/elementwise.hpp>
#include <simulationengine/algorithms/fastprng.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Aerogel : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.99f;
        map.thermal_conductivities(x, y) = 0.01f;
        uint32_t grayscale = 0xAA + fastprng::get_u64() % 0x12;
        map.colors(x, y) = rgba8888(grayscale, grayscale, grayscale, 0x40);
        map.tags(x, y) = MtlTag::Solid;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
        map.material_indices(x, y) = m_idx;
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

MaterialController &stockmaterials::aerogel()
{
    static Aerogel aerogel;
    return aerogel;
}
