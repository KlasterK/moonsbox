#include <algorithm>
#include <simulationengine/core/materialregistry.hpp>
#include <simulationengine/core/materialcontroller.hpp>
#include <format>

void MaterialRegistry::register_controllers(std::span<const MaterialKeyValue> ctls)
{
    const size_t previous_table_size = m_material_table_user_order.size();
    m_material_table_user_order.insert(
        m_material_table_user_order.begin(),
        ctls.begin(),
        ctls.end()
    );
    m_material_table_sorted.insert(
        m_material_table_sorted.begin(),
        ctls.begin(),
        ctls.end()
    );
    std::ranges::sort(m_material_table_sorted);

    for(size_t i{previous_table_size}; i < m_material_table_user_order.size(); ++i)
    {
        m_material_table_user_order[i].second->on_register(*this, i);
    }
}

void MaterialRegistry::notify_registration_finished()
{
    for(size_t i{}; i < m_material_table_user_order.size(); ++i)
        m_material_table_user_order[i].second->on_register_finish(*this, i);
}

MaterialController &MaterialRegistry::controller_by_name(std::string_view name) const
{
    auto it = std::ranges::lower_bound(
        m_material_table_sorted,
        name,
        {},
        &MaterialKeyValue::first
    );
    if(it == m_material_table_sorted.end())
        throw std::logic_error(std::format("MaterialRegistry::with_name: no material registered with name {}", name));
    return *it->second;
}

MaterialIndexType MaterialRegistry::user_order_index_by_name(std::string_view name) const
{
    auto it = std::ranges::find(
        m_material_table_user_order,
        name,
        &MaterialKeyValue::first
    );
    if(it == m_material_table_user_order.end())
        throw std::logic_error(std::format("MaterialRegistry::with_name: no material registered with name {}", name));
    return it - m_material_table_user_order.begin();
}

std::span<const MaterialRegistry::MaterialKeyValue>
MaterialRegistry::get_materials_user_order() const
{
    return m_material_table_user_order;
}

std::span<const MaterialRegistry::MaterialKeyValue>
MaterialRegistry::get_materials_sorted() const
{
    return m_material_table_sorted;
}

const MaterialRegistry::PlaySoundCallback &
MaterialRegistry::get_play_sound_callback() const
{
    return m_play_sound_cb;
}

void MaterialRegistry::set_play_sound_callback(PlaySoundCallback &&cb)
{
    m_play_sound_cb = std::move(cb);
}
