#include <simulationengine/core/gamemap.hpp>
#include <simulationengine/materials/allmaterials.hpp>

class Plus100K : public MaterialController
{
public:
    void init_point(GameMap &map, size_t x, size_t y) override
    {
        map.temps(x, y) += 100.f;
    }
};

MaterialController &stockmaterials::plus_100k()
{
    static Plus100K plus_100k;
    return plus_100k;
}
