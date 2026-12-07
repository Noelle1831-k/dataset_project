#include "common.hpp"

using namespace std;
using namespace engine;

static int parse_run_id(const string &value) {
    return static_cast<int>(parse_integer(value, 1, 100000000));
}

static string dispatch(const Parsed &parsed, OperationEngine &engine) {
    const map<string, string> &fields = parsed.fields;
    if (parsed.command == "INIT") {
        require_keys(fields, {"level", "budget"});
        int level = static_cast<int>(parse_integer(fields.at("level"), 1, 20));
        int budget = static_cast<int>(parse_integer(fields.at("budget"), 40, 2000));
        return engine.init(level, budget);
    }
    if (parsed.command == "MOVE") {
        require_keys(fields, {"run", "dir"});
        return engine.move(parse_run_id(fields.at("run")), parse_direction(fields.at("dir")));
    }
    if (parsed.command == "UNDO") {
        require_keys(fields, {"run", "count"});
        int count = static_cast<int>(parse_integer(fields.at("count"), 1, 100));
        return engine.undo(parse_run_id(fields.at("run")), count);
    }
    if (parsed.command == "INSPECT") {
        require_keys(fields, {"run"}, {"cell"});
        int run_id = parse_run_id(fields.at("run"));
        if (fields.count("cell") != 0) {
            Run *run = engine.registry().get(run_id);
            if (run == nullptr) {
                fail("NOT_FOUND");
            }
            pair<int, int> cell = parse_cell(fields.at("cell"), run->height, run->width);
            return engine.inspect(run_id, cell.first, cell.second, true);
        }
        return engine.inspect(run_id, 0, 0, false);
    }
    if (parsed.command == "SCORE") {
        require_keys(fields, {"run"});
        return engine.score(parse_run_id(fields.at("run")));
    }
    if (parsed.command == "STATS") {
        require_keys(fields, {});
        return engine.stats();
    }
    fail("UNKNOWN_CMD");
}

static bool is_blank(const string &line) {
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (is_blank(line)) {
            continue;
        }
        try {
            Parsed parsed = parse_line(line);
            if (parsed.command == "EXIT") {
                require_keys(parsed.fields, {});
                cout << "BYE\n";
                return 0;
            }
            cout << dispatch(parsed, engine) << "\n";
        } catch (const ProtoError &error) {
            cout << "ERR " << error.code << "\n";
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
