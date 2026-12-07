#include "AABB.h"
#include "Vec3.h"

#include <cmath>
#include <cstdlib>

int main() {
    AABB::CreateNewThreadStorage();
    AABB::CreateNewThreadStorage();
    Vec3::CreateNewThreadStorage();

    AABB* box = AABB::newTemp(0.0, 0.0, 0.0, 1.0, 1.0, 1.0);
    AABB* overlap = AABB::newTemp(0.5, 0.5, 0.5, 1.5, 1.5, 1.5);
    AABB* separated = AABB::newTemp(1.0, 0.0, 0.0, 2.0, 1.0, 1.0);

    if (!box->intersects(overlap) || box->intersects(separated)) {
        return EXIT_FAILURE;
    }

    AABB* moving = AABB::newTemp(-2.0, 0.0, 0.0, -1.0, 1.0, 1.0);
    if (std::fabs(box->clipXCollide(moving, 3.0) - 1.0) > 1e-9) {
        return EXIT_FAILURE;
    }

    Vec3* inside = Vec3::newTemp(0.5, 0.5, 0.5);
    Vec3* onLowerBound = Vec3::newTemp(0.0, 0.5, 0.5);
    if (!box->contains(inside) || box->contains(onLowerBound) ||
        !box->containsIncludingLowerBound(onLowerBound)) {
        return EXIT_FAILURE;
    }

    AABB::ReleaseThreadStorage();
    return EXIT_SUCCESS;
}
