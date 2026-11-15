#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Minus100K : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) = std::max(0.001f, map.temps(x, y) - 100.f);
    }
};

MaterialController &stockmaterials::minus_100k()
{
    static Minus100K minus_100k;
    return minus_100k;
}
