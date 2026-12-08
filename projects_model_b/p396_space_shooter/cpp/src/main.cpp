#include "common.hpp"

namespace engine {
namespace {
std::vector<std::string> route(const std::string& command,
                               const std::map<std::string, std::string>& fields,
                               Registry& reg, Engine& engine) {
    if (command == "INIT") return engine.init(fields);
    if (command == "SPAWN") return engine.spawn(fields);
    if (command == "FIRE") return engine.fire(fields);
    if (command == "MOVE") return engine.move(fields);
    if (command == "UPGRADE") return engine.upgrade(fields);
    if (command == "ROLLBACK") return engine.rollback(fields);
    if (command == "REPORT") {
        const auto mode_it = fields.find("mode");
        if (mode_it == fields.end()) return {"ERR ARG"};
        const std::string mode = mode_it->second;
        if (mode == "state") {
            return require_keys(fields, {"mode"}).empty() ? render_state(reg) : std::vector<std::string>{"ERR ARG"};
        }
        if (mode == "stats") {
            return require_keys(fields, {"mode"}).empty() ? render_stats(reg) : std::vector<std::string>{"ERR ARG"};
        }
        if (mode == "enemies") return render_enemies(reg, fields);
        if (mode == "top") return render_top(reg, fields);
        return {"ERR ARG"};
    }
    return {"ERR COMMAND"};
}

bool known_command(const std::string& command) {
    static const std::vector<std::string> names = {
        "INIT", "SPAWN", "FIRE", "MOVE", "UPGRADE", "ROLLBACK", "REPORT"};
    return std::find(names.begin(), names.end(), command) != names.end();
}
}  // namespace
}  // namespace engine

int main() {
    using namespace engine;
    Registry registry;
    Journal journal;
    Engine engine(registry, journal);
    std::string raw;
    while (std::getline(std::cin, raw)) {
        ParseResult parsed = parse_line(raw);
        if (parsed.blank) continue;
        if (parsed.status != Status::Ok) {
            std::cout << "ERR SYNTAX\n";
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (!parsed.fields.empty()) {
                std::cout << "ERR ARG\n";
                continue;
            }
            break;
        }
        if (!known_command(parsed.command)) {
            std::cout << "ERR COMMAND\n";
            continue;
        }
        if (!registry.initialized && parsed.command != "INIT") {
            std::cout << "ERR STATE\n";
            continue;
        }
        for (const std::string& line : route(parsed.command, parsed.fields, registry, engine)) {
            std::cout << line << '\n';
        }
    }
    return 0;
}
