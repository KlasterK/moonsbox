#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/algorithms/fastprng.hpp>
#include <simulationengine/algorithms/materialutils.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Sand : public MaterialController
{
private:
    static constexpr int32_t SandColorR = 0xFF, SandColorB = 0, SandColorA = 0xFF;
    struct Aux
    {
        bool is_glass{};
        int32_t sand_color_g{};
    };

public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = 300.f;
        map.heat_capacities(x, y) = 0.3f;
        map.thermal_conductivities(x, y) = 0.1f;
        map.tags(x, y) = MtlTag::Bulk;
        map.auxs(x, y).emplace<Aux>(false, 0x99 + fastprng::get_u64() % (0xFF - 0x99));
        map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Sand;
        map.material_indices(x, y) = m_idx;
    }

    void static_update_point(GameMap &map, size_t x, size_t y) override
    {
        auto *aux = std::any_cast<Aux>(&map.auxs(x, y));
        if(aux == nullptr)
            return;

        auto temp = static_cast<int32_t>(map.temps(x, y));

        if(aux->is_glass)
            map.colors(x, y) = rgba8888(
                map_clamp(temp, 400, 1973, 0x96, 0xFF),
                map_clamp(temp, 400, 1973, 0x94, 0x88),
                map_clamp(temp, 400, 1973, 0x77, 0x00),
                map_clamp(temp, 400, 1973, 0x55, 0x85)
            );
        else
            map.colors(x, y) = rgba8888(
                SandColorR,
                map_clamp(temp, 400, 1973, aux->sand_color_g, 0x66),
                SandColorB,
                map_clamp(temp, 400, 1973, SandColorA, 0xAA)
            );

        if(temp > 1973)
        {
            if(!aux->is_glass)
            {
                aux->is_glass = true;
                m_registry->get_play_sound_callback()("convert.Sand_to_glass", std::nullopt, false);
            }

            map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Liquid;
            map.tags(x, y) = MtlTag::Liquid;
        }
        else if(!aux->is_glass)
        {
            map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Sand;
            map.tags(x, y) = MtlTag::Bulk;
        }
        else
        {
            map.physical_behaviors(x, y) = MaterialPhysicalBehavior::Null;
            map.tags(x, y) = MtlTag::Solid;
        }
    }

    bool is_placeable_on(GameMap &map, size_t x, size_t y) override
    {
        return map.tags(x, y) & (MtlTag::Movable | MtlTag::Space);
    }

    std::pair<std::vector<uint8_t>, SemanticVersion>
    serialize(const GameMap &map, size_t x, size_t y) override
    {
        auto *aux = std::any_cast<Aux>(&map.auxs(x, y));
        if(aux == nullptr)
            return {};

        return {
            {aux->is_glass, static_cast<uint8_t>(aux->sand_color_g)},
            {2, 0, 0, 0}
        };
    }

    DeserializationResult deserialize(GameMap &map, size_t x, size_t y,
                                      std::span<const uint8_t> data,
                                      SemanticVersion ver) override
    {
        if(data.size() != 2)
            return DeserializationResult::InvalidDataLength;
        if(ver.major < 2)
            return DeserializationResult::VersionTooOld;
        if(ver.major > 2 || ver.minor > 0)
            return DeserializationResult::VersionTooNew;

        map.auxs(x, y).emplace<Aux>(data[0], data[1]);
        return DeserializationResult::Success;
    }

    void on_register_finish(MaterialRegistry &registry, MaterialIndexType idx) override
    {
        m_registry = &registry;
        m_idx = idx;
    }

    void play_place_sound() override
    {
        m_registry->get_play_sound_callback()("material.Sand", std::nullopt, false);
    }

private:
    MaterialRegistry *m_registry{};
    MaterialIndexType m_idx{};
};

MaterialController &stockmaterials::sand()
{
    static Sand sand;
    return sand;
}
