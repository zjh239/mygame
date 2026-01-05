add_requires("entt", "spdlog")
-- add_requires("libsdl3", "libsdl3_image", "libsdl3_ttf")
add_rules("mode.debug", "mode.release")

target("ecs")
	set_kind("binary")
-- 	add_files("tower_defence/*.cxx")
	add_files("ecs_fighter/platform/*")
	add_files("ecs_fighter/core/*")
	add_files("ecs_fighter/*.cxx", "ecs_fighter/*.cpp")

	add_files("ext/imgui/*.cpp")
	add_files("ext/imgui/backends/imgui_impl_sdl3.cpp")
	add_files("ext/imgui/backends/imgui_impl_sdlrenderer3.cpp")

	add_includedirs("ext/imgui", "ext/imgui/backends")
	add_includedirs("ecs_fighter/platform")

	add_links("SDL3", "SDL3_image", "SDL3_ttf")

	set_languages("c++20")
	add_defines("SPDLOG_FMT_EXTERNAL")

	add_packages("entt", "spdlog", "imgui")

	set_targetdir("build")
	set_policy("build.c++.modules", true)
