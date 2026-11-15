#ifndef MOOX_MATERIALREGISTRY_HPP
#define MOOX_MATERIALREGISTRY_HPP

#include <span>
#include <string_view>
#include <vector>
#include <optional>
#include <utility>
#include <simulationengine/core/compat.hpp>
#include <simulationengine/core/materialdefs.hpp>

class MaterialController;

class MaterialRegistry
{
public:
    using MaterialKeyValue = std::pair<std::string_view, MaterialController *>;

    using PlaySoundCallback = MoveOnlyOrOldFunction<void(
        std::string_view name,
        std::optional<std::string_view> category,
        bool do_override
    ) const>;

public:
    void register_controllers(std::span<const MaterialKeyValue> ctls);
    void notify_registration_finished();

    MaterialController &controller_by_name(std::string_view name) const; // O(log n)
    MaterialIndexType user_order_index_by_name(std::string_view name) const; // O(n)

    std::span<const MaterialKeyValue> get_materials_user_order() const;
    std::span<const MaterialKeyValue> get_materials_sorted() const;

    const PlaySoundCallback &get_play_sound_callback() const;
    void set_play_sound_callback(PlaySoundCallback &&cb);

private:
    std::vector<MaterialKeyValue> m_material_table_user_order;
    std::vector<MaterialKeyValue> m_material_table_sorted;
    PlaySoundCallback m_play_sound_cb
        = [](std::string_view, std::optional<std::string_view>, bool) {};
};

#endif // MOOX_MATERIALREGISTRY_HPP
