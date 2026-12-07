#include "../IOSWorldPreamble.h"
#include "Mth.h"
#include "Random.h"
#include "TilePos.h"
#include "Vec3.h"

#include <cmath>
#include <cstdlib>

int main() {
    if (Mth::floor(3.9) != 3 || Mth::floor(-3.1) != -4) {
        return EXIT_FAILURE;
    }
    if (Mth::clamp(12, 0, 10) != 10 ||
        std::fabs(Mth::sin(0.0f)) > 1e-6f ||
        std::fabs(Mth::cos(0.0f) - 1.0f) > 1e-4f) {
        return EXIT_FAILURE;
    }

    Vec3::CreateNewThreadStorage();
    Vec3* point = Vec3::newTemp(-1.2, 4.8, 15.0);
    TilePos position(point);
    if (position.x != -2 || position.y != 4 || position.z != 15) {
        return EXIT_FAILURE;
    }

    TilePos first(1, 2, 3);
    TilePos same(1, 2, 3);
    TilePos different(1, 2, 4);
    if (!TilePos::eq_test(first, same) || TilePos::eq_test(first, different) ||
        TilePos::hash_fnct(first) != TilePos::hash_fnct(same)) {
        return EXIT_FAILURE;
    }

    Vec3::ReleaseThreadStorage();
    return EXIT_SUCCESS;
}
