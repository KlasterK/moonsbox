#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/fastprng.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Absorbent : public MaterialController
{
public:
    std::pair<std::vector<uint8_t>, SemanticVersion> 
        serialize(const GameMap &map, size_t x, size_t y) override
    {
        auto *aux = std::any_cast<int32_t>(&map.auxs(x, y));
        if(aux == nullptr)
            return {};

        return { 
            {static_cast<uint8_t>(*aux)},
            {2, 0, 0, 0}
        };
    }

    DeserializationResult deserialize(GameMap &map, size_t x, size_t y, 
                                            std::span<const uint8_t> data, 
                                            SemanticVersion ver) override
    { 
        if(data.size() != 1)
            return DeserializationResult::InvalidDataLength;

        if(ver.major < 2)
            return DeserializationResult::VersionTooOld;

        if(ver.major > 2 || ver.minor > 0)
            return DeserializationResult::VersionTooNew;

        map.auxs(x, y).emplace<int32_t>(data[0]);
        return DeserializationResult::Success;
    }

    void init_point(GameMap &map, size_t x, size_t y) override
    {
        uint32_t grayscale = 0xDD + fastprng::get_u64() % (0xFF - 0xDD);
        uint32_t yellowness = 0x11 + fastprng::get_u64() % (0x33 - 0x11);
        map.colors(x, y) = rgba8888(grayscale, grayscale, grayscale - yellowness);
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.3f;
        map.thermal_conductivities(x, y) = 0.1f;
        map.tags(x, y) = MtlTag::Float;
        map.auxs(x, y).emplace<int32_t>(fastprng::get_u64() % 200);
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Sand;
        map.material_indices(x, y) = m_idx;
    }

    void dynamic_update_point(GameMap &map, size_t x, size_t y) override
    {
        auto *ttl = std::any_cast<int32_t>(&map.auxs(x, y));
        if(ttl == nullptr)
            return;

        for(auto [dx, dy] : MooreDeltas)
        {
            if(!map.in_bounds(x+dx, y+dy) || ~map.tags(x+dx, y+dy) & MtlTag::Liquid)
                continue;

            m_space->init_point(map, x+dx, y+dy);
            *ttl -= 50;
        }

        if(*ttl < 0)
            m_space->init_point(map, x, y);
        else
            *ttl -= 1;
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return map.tags(x, y) & (MtlTag::Flowable | MtlTag::Float);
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

MaterialController &stockmaterials::absorbent()
{
    static Absorbent absorbent;
    return absorbent;
}
