add_requires("entt", "spdlog")
-- add_requires("libsdl3", "libsdl3_image", "libsdl3_ttf")
add_rules("mode.debug", "mode.release")

target("ecs")
	set_kind("binary")

	add_includedirs("ecs_td", "ecs_td/scene", "ecs_td/systems")

	add_files("ecs_td/platform/*.cxx")--, "ecs_td/platform/*.cpp")
	add_files("ecs_td/core/*.cxx")--, "ecs_td/core/*.cpp")
	add_files("ecs_td/scene/*.cxx", "ecs_td/scene/*.cpp")
	add_files("ecs_td/systems/*.cpp")--, "ecs_td/systems/*.cxx")
	add_files("ecs_td/*.cxx", "ecs_td/*.cpp")

	add_files("ext/imgui/*.cpp")
	add_files("ext/imgui/backends/imgui_impl_sdl3.cpp")
	add_files("ext/imgui/backends/imgui_impl_sdlrenderer3.cpp")

	add_includedirs("ext/imgui", "ext/imgui/backends")

	add_links("SDL3", "SDL3_image", "SDL3_ttf")

	set_languages("c++20")
	add_defines("SPDLOG_FMT_EXTERNAL")

	add_packages("entt", "spdlog", "imgui")

	set_targetdir("build")
	set_policy("build.c++.modules", true)
