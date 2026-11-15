#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

constexpr uint32_t SolidColor  = 0x6D8EC9BB;
constexpr uint32_t LiquidColor = 0x5376B899;
constexpr uint32_t GasColor    = 0x376CFF66;

class Propane : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.3f;
        map.thermal_conductivities(x, y) = 0.5f;
        map.colors(x, y) = GasColor;
        map.tags(x, y) = MtlTag::Gas;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::LightGas;
        map.material_indices(x, y) = m_idx;
    }

    void static_update_point(GameMap &map, size_t x, size_t y) override
    {
        float temp = map.temps(x, y);
        auto tags = map.tags(x, y);

        if(temp > 700.f)
        {
            m_fire->init_point(map, x, y);
            m_fire->play_place_sound();
            map.temps(x, y) = std::max(temp, 2800.f);

            for(auto [dx, dy] : MooreDeltas)
            {
                if(!map.in_bounds(x + dx, y + dy) || map.material_indices(x + dx, y + dy) != m_idx)
                    continue;

                m_fire->init_point(map, x + dx, y + dy);
                map.temps(x + dx, y + dy) = std::max(temp, 2800.f);
            }
        }
        else if(tags & MtlTag::Solid)
        {
            if(temp > 85.f)
            {
                map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Liquid;
                map.tags(x, y) = MtlTag::Liquid;
                map.colors(x, y) = LiquidColor;
            }
        }
        else if(tags & MtlTag::Liquid)
        {
            if(temp < 80.f)
            {
                map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
                map.tags(x, y) = MtlTag::Solid;
                map.colors(x, y) = SolidColor;
            }
            else if(temp > 235.f)
            {
                map.physical_behaviors(x, y) = MaterialPhysicalBehavior::LightGas;
                map.tags(x, y) = MtlTag::Gas;
                map.colors(x, y) = GasColor;
            }
        }
        else if(tags & MtlTag::Gas)
        {
            if(temp < 230.f)
            {
                map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Liquid;
                map.tags(x, y) = MtlTag::Liquid;
                map.colors(x, y) = LiquidColor;
            }
        }
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return map.tags(x, y) & MtlTag::Sparseness;
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_idx = idx;
        m_fire = &registry.controller_by_name("Fire");
    }

private:
    MaterialIndexType m_idx{};
    MaterialController *m_fire{};
};

MaterialController &stockmaterials::propane()
{
    static Propane propane;
    return propane;
}
