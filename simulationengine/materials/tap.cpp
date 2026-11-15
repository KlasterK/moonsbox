#include <cstring>
#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/fastprng.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Tap : public MaterialController
{
public:
    std::pair<std::vector<uint8_t>, SemanticVersion> 
        serialize(const GameMap &map, size_t x, size_t y) override
    {
        auto *aux = std::any_cast<MaterialIndexType>(&map.auxs(x, y));
        if(aux == nullptr)
            return {};

        auto name = m_registry->get_materials_user_order()[*aux].first;
        return {
            std::vector<uint8_t>(name.begin(), name.end()),
            {2, 0, 0, 0}
        };
    }

    inline DeserializationResult deserialize(GameMap &map, size_t x, size_t y, 
                                            std::span<const uint8_t> data, 
                                            SemanticVersion ver) override
    {
        if(ver.major < 2)
            return DeserializationResult::VersionTooOld;

        if(ver.major > 2 || ver.minor > 0)
            return DeserializationResult::VersionTooNew;

        std::string_view name{reinterpret_cast<const char *>(data.data()), data.size()};
        try
        {
            map.auxs(x, y) = m_registry->user_order_index_by_name(name);
        }
        catch(const std::logic_error &)
        {
            return DeserializationResult::MissingDependency;
        }
        return DeserializationResult::Success;
    }

    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.2f;
        map.thermal_conductivities(x, y) = 0.6f;
        map.colors(x, y) = 0x67A046FF;
        map.tags(x, y) = MtlTag::Solid;
        map.auxs(x, y).reset();
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
        map.material_indices(x, y) = m_idx;
    }

    void dynamic_update_point(GameMap &map, size_t x, size_t y) override
    {
        auto *aux = std::any_cast<MaterialIndexType>(&map.auxs(x, y));
        if(aux == nullptr)
        {
            for(auto [dx, dy] : VonNeumannDeltas)
            {
                if(!map.in_bounds(x+dx, y+dy) || ~map.tags(x+dx, y+dy) & MtlTag::Movable)
                    continue;

                map.auxs(x, y) = map.material_indices(x+dx, y+dy);
                break;
            }
        }
        else if(fastprng::probability(1, 6))
        {
            for(auto [dx, dy] : VonNeumannDeltas)
            {
                if(!map.in_bounds(x+dx, y+dy))
                    continue;

                if(map.tags(x+dx, y+dy) & MtlTag::Space)
                {
                    auto &ctl = *m_registry->get_materials_user_order()[*aux].second;
                    ctl.init_point(map, x+dx, y+dy);
                    ctl.play_place_sound();
                }
            }
        }
        else if(fastprng::probability(1, 30))
        {
            for(auto [dx, dy] : MooreDeltas)
            {
                if(!map.in_bounds(x+dx, y+dy))
                    continue;

                if(map.material_indices(x+dx, y+dy) == m_idx)
                    map.auxs(x+dx, y+dy) = *aux;
            }
        }
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return ~map.tags(x, y) & MtlTag::Unbreakable;
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_idx = idx;
        m_registry = &registry;
    }

private:
    MaterialIndexType m_idx{};
    MaterialRegistry *m_registry{};
};

MaterialController &stockmaterials::tap()
{
    static Tap tap;
    return tap;
}
