#include "common.hpp"

#include <iostream>

namespace engine {
namespace {

const i64 REPORT_DEFAULT_TOP = 5;

bool is_blank(const std::string &line) {
    return line.find_first_not_of(" \t\r\n\v\f") == std::string::npos;
}

Status dispatch(Engine &engine, Registry &registry, const Decoded &decoded,
                std::vector<std::string> &output, bool &stop) {
    stop = false;
    const std::string &command = decoded.command;
    const Args &args = decoded.args;
    std::string line;
    if (command == "DEPLOY") {
        Status status = engine.deploy(args.runner, args.archetype, args.pace, args.health, line);
        if (status == Status::Ok) {
            output.push_back(line);
        }
        return status;
    }
    if (command == "TICK") {
        Status status = engine.tick(args.n, line);
        if (status == Status::Ok) {
            output.push_back(line);
        }
        return status;
    }
    if (command == "RESTOCK") {
        Status status = engine.restock(args.runner, args.units, line);
        if (status == Status::Ok) {
            output.push_back(line);
        }
        return status;
    }
    if (command == "ENGAGE") {
        Status status = engine.engage(args.runner, args.zombies, line);
        if (status == Status::Ok) {
            output.push_back(line);
        }
        return status;
    }
    if (command == "ROLLBACK") {
        Status status = engine.rollback(args.steps, line);
        if (status == Status::Ok) {
            output.push_back(line);
        }
        return status;
    }
    if (command == "FILTER") {
        output = render_filter(filter_runners(registry.items(), args));
        return Status::Ok;
    }
    if (command == "REPORT") {
        i64 top = args.has_top ? args.top : REPORT_DEFAULT_TOP;
        std::vector<const Runner *> board = leaderboard(registry.items(), top);
        Summary summary = summarize(registry.items());
        output = render_report(summary, board);
        return Status::Ok;
    }
    if (command == "INSPECT") {
        const Runner *runner = registry.get(args.runner);
        if (runner == nullptr) {
            return Status::NotFound;
        }
        output.push_back(render_inspect(*runner));
        return Status::Ok;
    }
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return Status::Ok;
    }
    return Status::UnknownCommand;
}

}  // namespace

int run() {
    Registry registry;
    Journal journal;
    Engine engine(registry, journal);
    std::string raw;
    while (std::getline(std::cin, raw)) {
        if (is_blank(raw)) {
            continue;
        }
        Decoded decoded = decode_command(raw);
        if (!decoded.ok) {
            std::cout << "ERR " << code_of(decoded.code) << "\n";
            continue;
        }
        std::vector<std::string> output;
        bool stop = false;
        Status status = dispatch(engine, registry, decoded, output, stop);
        if (status != Status::Ok) {
            std::cout << "ERR " << code_of(status) << "\n";
            continue;
        }
        if (stop) {
            break;
        }
        for (const std::string &line : output) {
            std::cout << line << "\n";
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run();
}
