#include "common.hpp"

namespace {
using namespace engine;

struct Dispatch {
    std::vector<std::string> lines;
    bool stop;
};

std::vector<std::string> runFilter(OperationEngine &engine, const std::vector<std::string> &args) {
    std::string sport = resolveSport(args[0]);
    i64 minScore = decodeInt(args[1], 0, 10000);
    return renderFilter(engine.repo(), sport, minScore);
}

std::vector<std::string> runLeaderboard(OperationEngine &engine, const std::vector<std::string> &args) {
    i64 limit = decodeInt(args[0], 1, 100);
    return renderLeaderboard(engine.repo(), limit);
}

std::vector<std::string> runState(OperationEngine &engine) {
    std::vector<std::string> lines;
    std::string line = "OK STATE athletes=" + std::to_string(engine.repo().size());
    line += " samples=" + std::to_string(engine.repo().sampleCount());
    line += " scored=" + std::to_string(engine.repo().scoredCount());
    line += " seq=" + std::to_string(engine.journal().size());
    lines.push_back(line);
    return lines;
}

Dispatch dispatchCommand(OperationEngine &engine, const std::string &command,
                          const std::vector<std::string> &args) {
    if (command == "EXIT" || command == "QUIT") {
        return Dispatch{{}, true};
    }
    if (command == "REGISTER") {
        requireArity(args, 2);
        return Dispatch{engine.cmdRegister(args), false};
    }
    if (command == "CAPTURE") {
        requireArity(args, 4);
        return Dispatch{engine.cmdCapture(args), false};
    }
    if (command == "EVAL") {
        requireArity(args, 1);
        return Dispatch{engine.cmdEval(args), false};
    }
    if (command == "REPORT") {
        requireArity(args, 1);
        return Dispatch{engine.cmdReport(args), false};
    }
    if (command == "ROLLBACK") {
        requireArity(args, 1);
        return Dispatch{engine.cmdRollback(args), false};
    }
    if (command == "FILTER") {
        requireArity(args, 2);
        return Dispatch{runFilter(engine, args), false};
    }
    if (command == "LEADERBOARD") {
        requireArity(args, 1);
        return Dispatch{runLeaderboard(engine, args), false};
    }
    if (command == "STATE") {
        requireArity(args, 0);
        return Dispatch{runState(engine), false};
    }
    throw EngineError("UNKNOWN_CMD");
}

int runLoop() {
    OperationEngine engine;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        try {
            ParsedLine parsed = parseLine(raw);
            if (parsed.command.empty()) {
                continue;
            }
            Dispatch result = dispatchCommand(engine, parsed.command, parsed.args);
            for (const std::string &line : result.lines) {
                std::cout << line << '\n';
            }
            if (result.stop) {
                break;
            }
        } catch (const EngineError &err) {
            std::cout << "ERR " << err.code() << '\n';
        }
    }
    return 0;
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    return runLoop();
}
