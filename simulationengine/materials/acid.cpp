#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/elementwise.hpp>
#include <simulationengine/algorithms/fastprng.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Acid : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.7f;
        map.thermal_conductivities(x, y) = 0.3f;
        map.colors(x, y) = 0xFFFF00AA;
        map.tags(x, y) = MtlTag::Liquid;
        map.auxs(x, y).emplace<uint32_t>(1 + fastprng::get_u32() % 5);
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Liquid;
        map.material_indices(x, y) = m_idx;
    }

    void dynamic_update_point(GameMap &map, size_t x, size_t y) override
    {
        using namespace array_element_wise_operators;

        if(map.temps(x, y) > 375.f)
        {
            m_fox_tail->init_point(map, x, y);
            return;
        }

        auto [nb_x, nb_y] = std::array{x, y} + *fastprng::choice(MooreDeltas);
        if(!map.in_bounds(nb_x, nb_y))
            return;

        if (map.material_indices(nb_x, nb_y) != m_idx
            && ~map.tags(x, y) & MtlTag::Unbreakable
            && ~map.tags(x, y) & MtlTag::Sparseness)
        {
            map.temps(nb_x, nb_y) += 50.f;
            m_fox_tail->init_point(map, nb_x, nb_y);

            auto &ttl = std::any_cast<uint32_t &>(map.auxs(x, y));
            if(ttl == 0)
                m_space->init_point(map, x, y);
            else
                --ttl;
        }
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_idx = idx;
        m_space = &registry.controller_by_name("Space");
        m_fox_tail = &registry.controller_by_name("--fox-tail-NO2");
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return map.tags(x, y) & MtlTag::Flowable;
    }

private:
    MaterialIndexType m_idx{};
    MaterialController *m_space{}, *m_fox_tail{};
};

class FoxTailNO2 : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.colors(x, y) = rgba8888(
            map_clamp<int32_t>(fastprng::get_u8(), 0, 255, 0xAA, 0xFF),
            map_clamp<int32_t>(fastprng::get_u8(), 0, 255, 0x88, 0xAA),
            map_clamp<int32_t>(fastprng::get_u8(), 0, 255, 0x00, 0x33),
            0xCC
        );
        map.heat_capacities(x, y) = 0.3f;
        map.thermal_conductivities(x, y) = 0.5f;
        map.tags(x, y) = MtlTag::Gas;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::HeavyGas;
        map.material_indices(x, y) = m_idx;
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

MaterialController &stockmaterials::acid()
{
    static Acid acid;
    return acid;
}

MaterialController &utilitymaterials::fox_tail_no2()
{
    static FoxTailNO2 fox_tail_no2;
    return fox_tail_no2;
}
