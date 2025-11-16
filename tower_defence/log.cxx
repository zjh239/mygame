module;
#include <spdlog/spdlog.h>
// #include <spdlog/sinks/stdout_color_sinks.h>

export module log;

export namespace Log {
    inline void info(std::string_view msg) {
        spdlog::info(msg);
    }

    inline void warn(std::string_view msg) {
        spdlog::warn(msg);
    }

    inline void error(std::string_view msg) {
        spdlog::error(msg);
    }

    inline void set_level(int level) {
        spdlog::set_level(static_cast<spdlog::level::level_enum>(level));
    }
}

