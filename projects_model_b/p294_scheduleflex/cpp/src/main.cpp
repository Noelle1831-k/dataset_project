#include "common.hpp"

namespace engine {

namespace {

struct RouteResult {
    std::vector<std::string> lines;
    bool stop = false;
};

RouteResult route(OperationEngine &engine, const std::string &line) {
    RouteResult result;
    ParsedLine parsed;
    try {
        parsed = parseLine(line);
    } catch (const ProtocolError &error) {
        result.lines.push_back("ERR " + error.code);
        return result;
    }
    if (parsed.blank) {
        return result;
    }
    if (parsed.command == "EXIT" || parsed.command == "QUIT") {
        result.stop = true;
        return result;
    }
    try {
        if (parsed.command == "FILTER") {
            FilterSpec spec = buildFilter(parsed.args);
            result.lines = renderTasks(applyFilter(engine.repo.allTasks(), spec));
        } else if (parsed.command == "REPORT") {
            if (!parsed.args.empty()) {
                throw ProtocolError("SYNTAX");
            }
            result.lines = renderReport(engine.repo.allTasks(), engine.repo.windowBegin(),
                                        engine.repo.windowEnd());
        } else if (parsed.command == "REGISTER") {
            result.lines = engine.registerTask(parsed.args);
        } else if (parsed.command == "UPDATE") {
            result.lines = engine.updateTask(parsed.args);
        } else if (parsed.command == "REMOVE") {
            result.lines = engine.removeTask(parsed.args);
        } else if (parsed.command == "WINDOW") {
            result.lines = engine.setWindow(parsed.args);
        } else if (parsed.command == "SCHEDULE") {
            result.lines = engine.scheduleTask(parsed.args);
        } else if (parsed.command == "ROLLBACK") {
            result.lines = engine.rollback(parsed.args);
        } else {
            throw ProtocolError("UNKNOWN");
        }
    } catch (const ProtocolError &error) {
        result.lines = {"ERR " + error.code};
    } catch (const std::exception &) {
        result.lines = {"ERR SYNTAX"};
    }
    return result;
}

int run() {
    OperationEngine engine;
    std::string line;
    while (std::getline(std::cin, line)) {
        RouteResult result = route(engine, line);
        for (const std::string &output : result.lines) {
            std::cout << output << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}

}  // namespace

}  // namespace engine

int main() {
    return engine::run();
}
