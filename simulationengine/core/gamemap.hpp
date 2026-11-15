#pragma once
#include <simulationengine/core/materialdefs.hpp>
#include <simulationengine/core/materialcontroller.hpp>
#include <simulationengine/core/materialregistry.hpp>
#include <simulationengine/algorithms/drawing.hpp>
#include <cstddef>
#include <cstdint>
#include <array>
#include <any>
#include <cassert>
#include <memory>
#include <span>

#define MOOX_LAYERS \
    X(float, temps) \
    X(float, heat_capacities) \
    X(float, thermal_conductivities) \
    X(uint32_t, colors) \
    X(MaterialTags, tags) \
    X(MaterialPhysicalBehavior, physical_behaviors) \
    X(std::any, auxs) \
    X(MaterialIndexType, material_indices)

class GameMap
{
public:
    GameMap(size_t width, size_t height, drawing::MaterialFactory &material_factory)
        : m_width(width)
        , m_height(height)
        #define X(type, name) , m_##name##_data(std::make_unique_for_overwrite<type[]>(width * height))
        MOOX_LAYERS
        #undef X
    {
        drawing::fill(*this, material_factory);
    }

    GameMap(size_t width, size_t height, drawing::MaterialFactory &&material_factory)
        : GameMap(width, height, material_factory)
    {}

    size_t width()     const { return m_width; }
    size_t height()    const { return m_height; }
    size_t flat_size() const { return m_width * m_height; }

    size_t point_to_idx(size_t x, size_t y) const { return y * m_width + x; }
    std::array<size_t, 2> strides()         const { return {1, m_width}; }

    bool in_bounds(size_t x, size_t y) const { return x < m_width && y < m_height; }

    #define X(type, name) \
        const type &name(size_t x, size_t y) const \
        { \
            assert(x < m_width && y < m_height); \
            return m_##name##_data[y * m_width + x]; \
        } \
        type &name(size_t x, size_t y) \
        { \
            assert(x < m_width && y < m_height); \
            return m_##name##_data[y * m_width + x]; \
        } \
        std::span<const type> name##_span() const { return {m_##name##_data.get(), flat_size()}; } \
        std::span<type> name##_span() { return {m_##name##_data.get(), flat_size()}; }
    MOOX_LAYERS
    #undef X

    MaterialController &material_ctls(size_t x, size_t y, const MaterialRegistry &r) const
    {
        return *r.get_materials_user_order()[this->material_indices(x, y)].second;
    }

private:
    size_t m_width{};
    size_t m_height{};
    #define X(type, name) std::unique_ptr<type[]> m_##name##_data;
    MOOX_LAYERS
    #undef X
};

#undef MOOX_LAYERS
