#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>

using MaterialTags = uint8_t;
namespace MtlTag
{
    constexpr size_t SolidIdx       = 0;
    constexpr size_t BulkIdx        = 1;
    constexpr size_t LiquidIdx      = 2;
    constexpr size_t GasIdx         = 3;
    constexpr size_t SpaceIdx       = 4;
    constexpr size_t FloatIdx       = 5;
    constexpr size_t UnbreakableIdx = 6;
    constexpr size_t NonCopyableIdx = 7;
    constexpr size_t N              = 8;
    static_assert(N <= std::numeric_limits<MaterialTags>::digits);

    constexpr uint8_t Solid         = 1 << SolidIdx;
    constexpr uint8_t Bulk          = 1 << BulkIdx;
    constexpr uint8_t Liquid        = 1 << LiquidIdx;
    constexpr uint8_t Gas           = 1 << GasIdx;
    constexpr uint8_t Space         = 1 << SpaceIdx;
    constexpr uint8_t Float         = 1 << FloatIdx;
    constexpr uint8_t Unbreakable   = 1 << UnbreakableIdx;
    constexpr uint8_t NonCopyable   = 1 << NonCopyableIdx;

    constexpr uint8_t Sparseness    = Gas | Space;
    constexpr uint8_t Flowable      = Sparseness | Liquid;
    constexpr uint8_t Movable       = Bulk | Liquid | Gas | Float;
    constexpr uint8_t EveryTag      = 0xFF;
}

enum class MaterialPhysicalBehavior : uint8_t
{
    Null, Sand, Liquid, LightGas, HeavyGas
};
constexpr auto MaterialPhysicalBehaviorRevision = 20260124ULL;

struct SemanticVersion
{
    /// Standard SemVer components.
    int major{}, minor{}, patch{};
    /// Visual-only revision marker.
    /// Should not be used in compatibility checks.
    /// NUL means no revision marker.
    char revision{};
};

// If more materials appear, change it to uint16_t
using MaterialIndexType = uint8_t;
