#include "common.hpp"

#include <iostream>

namespace engine {

namespace {

std::string trimLine(const std::string& text) {
    std::size_t begin = 0;
    while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin])) != 0) {
        ++begin;
    }
    std::size_t end = text.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        --end;
    }
    return text.substr(begin, end - begin);
}

std::vector<std::string> errorLine(Status status) {
    return {"ERR " + statusCode(status)};
}

std::vector<std::string> handleFilter(const Args& args, const Registry& registry) {
    for (const Arg& arg : args) {
        if (arg.key != "field" && arg.key != "min" && arg.key != "max" &&
            arg.key != "sort" && arg.key != "order" && arg.key != "limit") {
            return errorLine(Status::BadArg);
        }
    }
    std::string field = "exposure";
    if (const Arg* value = findArg(args, "field")) {
        field = toLower(value->value);
    }
    std::string sortField = field;
    if (const Arg* value = findArg(args, "sort")) {
        sortField = toLower(value->value);
    }
    if (!isField(field) || !isField(sortField)) {
        return errorLine(Status::BadArg);
    }
    i64 low = -(static_cast<i64>(1) << 62);
    i64 high = static_cast<i64>(1) << 62;
    Status status = Status::Ok;
    if (findArg(args, "min") != nullptr) {
        status = readInt(args, "min", false, 0, low);
        if (status != Status::Ok) {
            return errorLine(status);
        }
    }
    if (findArg(args, "max") != nullptr) {
        status = readInt(args, "max", false, 0, high);
        if (status != Status::Ok) {
            return errorLine(status);
        }
    }
    if (low > high) {
        return errorLine(Status::Range);
    }
    std::string order = "asc";
    if (const Arg* value = findArg(args, "order")) {
        order = toLower(value->value);
    }
    if (order != "asc" && order != "desc") {
        return errorLine(Status::BadArg);
    }
    i64 limit = 0;
    if (findArg(args, "limit") != nullptr) {
        status = readInt(args, "limit", false, 0, limit);
        if (status != Status::Ok) {
            return errorLine(status);
        }
        if (!inRange(limit, 0, 64)) {
            return errorLine(Status::Range);
        }
    }
    std::vector<Frame> picked = filterFrames(registry, field, low, high, sortField,
                                             order == "desc", limit);
    std::string ids = "-";
    if (!picked.empty()) {
        ids.clear();
        for (std::size_t i = 0; i < picked.size(); ++i) {
            if (i > 0) {
                ids += ",";
            }
            ids += picked[i].id;
        }
    }
    return {"OK FILTER field=" + field + " count=" + std::to_string(picked.size()) + " ids=" + ids};
}

class Engine {
  public:
    Engine() : journal(registry) {}

    struct Result {
        std::vector<std::string> lines;
        bool stop = false;
    };

    Result execute(const std::string& command, const Args& args) {
        if (command == "EXIT" || command == "QUIT") {
            return Result{{}, true};
        }
        if (command == "ROLLBACK") {
            return Result{handleRollback(args), false};
        }
        if (command == "FILTER") {
            return Result{handleFilter(args, registry), false};
        }
        if (command == "REPORT") {
            std::string line;
            Status status = report(args, registry, line);
            if (status != Status::Ok) {
                return Result{errorLine(status), false};
            }
            return Result{{line}, false};
        }
        std::string line;
        Status status = dispatch(command, args, registry, line);
        if (status != Status::Ok) {
            return Result{errorLine(status), false};
        }
        journal.record();
        return Result{{line}, false};
    }

  private:
    std::vector<std::string> handleRollback(const Args& args) {
        if (findArg(args, "steps") == nullptr || args.size() != 1) {
            return errorLine(Status::BadArg);
        }
        i64 steps = 0;
        Status status = readInt(args, "steps", true, 0, steps);
        if (status != Status::Ok) {
            return errorLine(status);
        }
        if (steps < 1) {
            return errorLine(Status::BadArg);
        }
        status = journal.rollback(steps);
        if (status != Status::Ok) {
            return errorLine(status);
        }
        return {journal.describe(steps)};
    }

    Registry registry;
    JournalLog journal;
};

int runRepl() {
    Engine engine;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trimLine(raw);
        if (line.empty()) {
            continue;
        }
        Parsed parsed = parseLine(line);
        if (parsed.error != Status::Ok) {
            std::cout << "ERR " << statusCode(parsed.error) << "\n";
            continue;
        }
        Engine::Result result = engine.execute(parsed.command, parsed.args);
        for (const std::string& output : result.lines) {
            std::cout << output << "\n";
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}

} // namespace

} // namespace engine

int main() {
    return engine::runRepl();
}
