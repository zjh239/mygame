add_requires("entt", "imgui", "spdlog")

target("ecs")
	set_kind("binary")
-- 	add_files("tower_defence/*.cxx")
	add_files("ecs_fighter/*.cxx", "ecs_fighter/*.hpp", "ecs_fighter/*.cpp")

	add_links("SDL3", "SDL3_image", "SDL3_ttf")

	set_languages("c++20")
	add_defines("SPDLOG_FMT_EXTERNAL")

	add_packages("entt", "spdlog", "imgui")

	set_targetdir("build")
	set_policy("build.c++.modules", true)
