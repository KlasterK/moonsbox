#include <limits>
#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/fastprng.hpp>
#include <simulationengine/algorithms/drawing.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class LangtonAnt : public MaterialController
{
private:
    static constexpr auto DirectionsTable = std::to_array<std::array<int, 2>>({
        { 0,  1},
        { 1,  0},
        { 0, -1},
        {-1,  0},
    });
    static_assert(DirectionsTable.size() <= std::numeric_limits<uint8_t>::max());

    struct AntData
    {
        MaterialController &produced_material;
        uint8_t direction{};
        bool is_standing_on_black{};
        int was_updated_in_tick_num{};
    };

public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.2f;
        map.thermal_conductivities(x, y) = 0.8f;
        map.colors(x, y) = 0xBD8ABFFF;
        map.tags(x, y) = MtlTag::Bulk;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Sand;
        map.material_indices(x, y) = m_idx;
    }

    void pre_static_update(GameMap &) override
    {
        ++m_current_tick_num;
    }

    void dynamic_update_point(GameMap &map, size_t x, size_t y) override
    {
        AntData *data = std::any_cast<AntData>(&map.auxs(x, y));
        if(data == nullptr)
        {
            for(auto [dx, dy] : MooreDeltas)
            {
                size_t nb_x = x + dx, nb_y = y + dy;
                if (!map.in_bounds(nb_x, nb_y)
                    || ~map.tags(nb_x, nb_y) & MtlTag::Solid
                    || map.tags(nb_x, nb_y) & MtlTag::Unbreakable
                    || map.material_indices(nb_x, nb_y) == m_idx)
                {
                    continue;
                }

                uint8_t random_direction = fastprng::get_u8() % DirectionsTable.size();

                map.auxs(x, y) = AntData{
                    .produced_material = map.material_ctls(nb_x, nb_y, *m_registry),
                    .direction = random_direction,
                    .is_standing_on_black = false,
                };
                data = std::any_cast<AntData>(&map.auxs(x, y));

                map.tags(x, y) = MtlTag::Solid;
                map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
            }
            return;
        }

        if(data->was_updated_in_tick_num == m_current_tick_num)
            return;
        data->was_updated_in_tick_num = m_current_tick_num;

        data->direction = (data->direction +
                            (data->is_standing_on_black ? (DirectionsTable.size() - 1) : 1)
                          ) % DirectionsTable.size();

        size_t next_x = x + DirectionsTable[data->direction][0];
        size_t next_y = y + DirectionsTable[data->direction][1];

        if(!map.in_bounds(next_x, next_y) || map.tags(next_x, next_y) & MtlTag::Unbreakable)
            return;

        if(map.material_indices(next_x, next_y) == m_idx)
        {
            map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Sand;
            return;
        }

        if(map.physical_behaviors(x, y) != MaterialPhysicalBehavior::Null)
        {
            map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
        }

        bool is_current_black = data->is_standing_on_black;
        data->is_standing_on_black = map.tags(next_x, next_y) & MtlTag::Solid;
        drawing::copy(map, x, y, next_x, next_y);

        if(is_current_black)
            m_space->init_point(map, x, y);
        else
            data->produced_material.init_point(map, x, y);
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_registry = &registry;
        m_idx = idx;
        m_space = &registry.controller_by_name("Space");
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return map.tags(x, y) & (MtlTag::Space | MtlTag::Movable);
    }

    // TODO: Why there's no {de,}serialisation implemented?

private:
    MaterialRegistry *m_registry{};
    MaterialController *m_space{};
    int m_current_tick_num{};
    MaterialIndexType m_idx{};
};

MaterialController &stockmaterials::langton_ant()
{
    static LangtonAnt langton_ant;
    return langton_ant;
}
