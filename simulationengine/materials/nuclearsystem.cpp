#include <cstdint>
#include <print>
#include <simulationengine/core/materialdefs.hpp>
#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/drawing.hpp>
#include <simulationengine/algorithms/elementwise.hpp>
#include <simulationengine/algorithms/fastprng.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

struct NeutronData
{
    drawing::DotCopy underlying_dot;
    std::array<int, 2> direction;
    bool tick_parity{};
};

class Uranium : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.7f;
        map.thermal_conductivities(x, y) = 0.3f;
        map.colors(x, y) = 0x33FF99FF;
        map.tags(x, y) = MtlTag::Solid;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
        map.material_indices(x, y) = m_idx;
    }

    void dynamic_update_point(GameMap &map, size_t x, size_t y) override
    {
        using namespace array_element_wise_operators;

        if(map.temps(x, y) > 500.f)
        {
            m_mtl_neutron->init_point(map, x, y);
            return;
        }

        // auto [nb_x, nb_y] = std::array{x, y} + *fastprng::choice(g_moore_deltas);
        // if(!map.in_bounds(nb_x, nb_y))
        //     return;

        // const auto &nb_tags = map.tags(nb_x, nb_y);

        // if (map.material_ctls(nb_x, nb_y) != this
        //     && !nb_tags.test(MtlTag::Unbreakable)
        //     && !MtlTag::IsSparseness(nb_tags))
        // {
        //     map.temps(nb_x, nb_y) += 700.f;
        //     m_mtl_neutron->init_point(map, nb_x, nb_y);

        //     auto &ttl = std::any_cast<uint32_t &>(map.auxs(x, y));
        //     if(ttl == 0)
        //         m_space->init_point(map, x, y);
        //     else
        //         --ttl;
        // }
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return ~map.tags(x, y) & MtlTag::Unbreakable;
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_idx = idx;
        m_mtl_neutron = &registry.controller_by_name("--nuclear-neutron");
        m_space = &registry.controller_by_name("Space");
    }

private:
    MaterialIndexType m_idx{};
    MaterialController *m_space{};
    MaterialController *m_mtl_neutron{};
};

class NuclearNeutron : public MaterialController
{
private:
    void partial_init_point(GameMap &map, size_t x, size_t y)
    {
        map.colors(x, y) = rgba8888(
            map_clamp<int32_t>(fastprng::get_u8(), 0, 255, 0xAA, 0xFF),
            map_clamp<int32_t>(fastprng::get_u8(), 0, 255, 0x88, 0xAA),
            map_clamp<int32_t>(fastprng::get_u8(), 0, 255, 0x00, 0x33),
            0xCC
        );
        map.heat_capacities(x, y) = 0.9f;
        map.thermal_conductivities(x, y) = 0.5f;
        map.tags(x, y) = MtlTag::Solid | MtlTag::Unbreakable | MtlTag::NonCopyable;
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
        map.material_indices(x, y) = m_idx;
    }

public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        auto underlying_dot = drawing::DotCopy::clone(map, x, y);
        partial_init_point(map, x, y);
        map.auxs(x, y) = NeutronData{
            .underlying_dot = std::move(underlying_dot),
            .direction      = *fastprng::choice(MooreDeltas),
            .tick_parity    = m_current_tick_parity,
        };
    }

    void pre_static_update(GameMap &) override
    {
        m_current_tick_parity = !m_current_tick_parity;
    }

    void dynamic_update_point(GameMap &map, size_t x, size_t y) override
    {
        using namespace array_element_wise_operators;

        auto *data = std::any_cast<NeutronData>(&map.auxs(x, y));
        if(data == nullptr)
        {
            std::println("NuclearNeutron::dynamic_update_point: no NeutronData in aux at ({}; {})", x, y);
            return;
        }

        if(data->tick_parity == m_current_tick_parity)
            return;
        data->tick_parity = m_current_tick_parity;

        float my_temp = map.temps(x, y);
        data->underlying_dot.restore(map, x, y);
        map.temps(x, y) = my_temp;

        auto [nb_x, nb_y] = std::array{x, y} + data->direction;
        if(map.in_bounds(nb_x, nb_y))
        {
            if(map.tags(nb_x, nb_y) & MtlTag::NonCopyable)
                m_space->init_point(map, nb_x, nb_y);

            auto underlying_dot = drawing::DotCopy::clone(map, nb_x, nb_y);
            partial_init_point(map, nb_x, nb_y);
            map.temps(nb_x, nb_y) = my_temp;
            map.auxs(nb_x, nb_y) = NeutronData{
                .underlying_dot = std::move(underlying_dot),
                .direction      = data->direction,
                .tick_parity    = data->tick_parity,
            };
        }
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_idx = idx;
        m_space = &registry.controller_by_name("Space");
    }

private:
    MaterialIndexType m_idx{};
    MaterialController *m_space{};
    bool m_current_tick_parity{};
};

MaterialController &stockmaterials::uranium()
{
    static Uranium uranium;
    return uranium;
}

MaterialController &utilitymaterials::nuclear_neutron()
{
    static NuclearNeutron nuclear_neutron;
    return nuclear_neutron;
}
