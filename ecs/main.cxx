#include <spdlog/spdlog.h>
#include <entt/entt.hpp>

struct pos{
    float x;
    float y;
};

struct vel{
    float dx;
    float dy;
};

struct immovable_tag{};

struct tag{
    entt::id_type id;
    std::string value;
};

struct game_state{
    int score =0;
};

int main()
{
    using namespace entt::literals;

    spdlog::info("Welcome to spdlog!");
    entt::registry registry;

    entt::entity player = registry.create();
    registry.emplace<pos>(player, 10.0, 20.0);
    registry.emplace<vel>(player, 1.0, 1.0);

    entt::entity enemy = registry.create();
    registry.emplace<pos>(enemy, 100.0, 50.0);
    registry.emplace<vel>(enemy, 1.0, 1.0);

    entt::entity obstacle = registry.create();
    registry.emplace<pos>(obstacle, 80.0, 30.0);
    registry.emplace<immovable_tag>(obstacle);

    auto& player_pos = registry.get<pos>(player);
    spdlog::info("Player pos: {} {}", player_pos.x, player_pos.y);
    player_pos.x += 5.0;
    spdlog::info("Player pos: {} {}", player_pos.x, player_pos.y);

    registry.emplace<tag>(player, "player"_hs, "player");
    registry.emplace<tag>(enemy, "enemy"_hs), "enemy";

    std::string config_name = "obs";
    auto enemy_hs = entt::hashed_string{config_name.c_str()};

    // auto view = registry.view<tag, pos>();
    //
    // view.each([](const auto& entity_tag, const auto& pos){
    //     if (entity_tag.id == "player"_hs){
    //         spdlog::info("Found player, pos ({} {})", pos.x, pos.y);
    //     }
    //
    //     if (entity_tag.id == "enemy"_hs){
    //         spdlog::info("Found enemy, pos ({} {})", pos.x, pos.y);
    //     }
    // });

    // for (auto entity: view){
    //     // Can't use pos and vel here.'
    //     auto& posi = registry.get<pos>(entity);
    //     const auto& veli = view.get<vel>(entity);
    //     posi.x += veli.dx;
    //     posi.y += veli.dy;
    //     spdlog::info("Entity pos change: {} {}", posi.x, posi.y);
    // }

    registry.remove<vel>(player);

    registry.destroy(enemy);

    if (registry.valid(player)){
        spdlog::info("Player still valid!");
    }

    if (registry.valid(enemy)){
        spdlog::info("Enemy still valid!");
    }

    spdlog::error("Some error message with arg: {}", 1);

    spdlog::warn("Easy padding in numbers like {:08d}", 12);
    spdlog::critical("Support for int: {0:d};  hex: {0:x};  oct: {0:o}; bin: {0:b}", 42);
    spdlog::info("Support for floats {:03.2f}", 1.23456);
    spdlog::info("Positional args are {1} {0}..", "too", "supported");
    spdlog::info("{:<30}", "left aligned");

    spdlog::set_level(spdlog::level::debug); // Set global log level to debug
    spdlog::debug("This message should be displayed..");

    return 0;
}
