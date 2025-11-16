//
module;
#include <entt/entt.hpp>
export module sys;

struct tag{
    int a;
};

export {
    entt::registry registry;
    auto view = registry.view<tag>();

    view.each([](const auto& entity_tag){
        if (entity_tag.id == 10){
            spdlog::info("Found player, pos )");
        }

        // if (entity_tag.id == "enemy"_hs){
        //     spdlog::info("Found enemy, pos ({} {})", pos.x, pos.y);
        // }
    });
}
