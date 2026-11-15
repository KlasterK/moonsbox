#include <bitset>
#include <simulationengine/core/materialdefs.hpp>
#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/materials/allmaterials.hpp>

constexpr size_t BrickworkWidth  = 8;
constexpr size_t BrickworkHeight = 8;
constexpr std::array<std::bitset<BrickworkWidth>, BrickworkHeight> BrickworkPattern{
    0b11111111,
    0b10000000,
    0b10000000,
    0b10000000,
    0b11111111,
    0b00001000,
    0b00001000,
    0b00001000,
};

class UnbreakableWall : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.6f;
        map.thermal_conductivities(x, y) = 0.4f;
        map.colors(x, y) = BrickworkPattern[y % BrickworkHeight]
                           .test(x % BrickworkWidth)
                           ? 0xCCCCCCFF : 0xFFFFFFFF;
        map.tags(x, y) = MtlTag::Solid | MtlTag::Unbreakable;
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

MaterialController &stockmaterials::unbreakable_wall()
{
    static UnbreakableWall unbreakable_wall;
    return unbreakable_wall;
}
