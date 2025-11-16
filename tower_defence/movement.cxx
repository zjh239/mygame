export module systems.movement;
#include <entt/entt.hpp>

import components.transform;
import components.velocity;

export{

void movementSystem(entt::registry& reg) {
    auto view = reg.view<Transform, Velocity>();

    for (auto entity : view) {
        auto &t = view.get<Transform>(entity);
        auto &v = view.get<Velocity>(entity);

        t.x += v.dx;
        t.y += v.dy;
    }
}
}

