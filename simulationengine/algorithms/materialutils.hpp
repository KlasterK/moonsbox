#pragma once
#include <array>
#include <algorithm>
#include <concepts>
#include <cstdint>

template<typename T>
requires std::is_integral_v<T> && std::is_signed_v<T>
T map_clamp(T value, T in_min, T in_max, T out_min, T out_max)
{
    T mapped = (value - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
    return std::clamp(mapped, std::min(out_min, out_max), std::max(out_min, out_max));
}

constexpr uint32_t rgba8888(uint8_t r = 0, uint8_t g = 0, uint8_t b = 0, uint8_t a = 255)
{
    return uint32_t(r) << 24 | uint32_t(g) << 16 | uint32_t(b) << 8 | uint32_t(a);
}

constexpr std::array<std::array<int, 2>, 4> VonNeumannDeltas{{
    { 0,  1},
    { 0, -1},
    { 1,  0},
    {-1,  0},
}};

constexpr std::array<std::array<int, 2>, 8> MooreDeltas{{
    { 0,  1},
    { 0, -1},
    { 1,  0},
    { 1,  1},
    { 1, -1},
    {-1,  0},
    {-1,  1},
    {-1, -1},
}};
