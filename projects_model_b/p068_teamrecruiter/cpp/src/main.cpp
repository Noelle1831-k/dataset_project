#include "common.hpp"
using namespace std;
using namespace engine;

struct CommandResult {
    vector<string> lines;
    bool stop = false;
};

static CommandResult handle_shortlist(OperationEngine& engine, const Pairs& pairs) {
    string error = reject_unknown(pairs, {"role", "min_skill", "sort", "order", "limit"});
    if (!error.empty()) return {{error}, false};
    string role_text = "ANY";
    auto role_entry = pairs.find("role");
    if (role_entry != pairs.end()) role_text = role_entry->second;
    string role = ROLE_ANY;
    string upper = role_text;
    for (char& ch : upper) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (upper != ROLE_ANY) {
        role = normalise_role(role_text);
        if (role.empty()) return {{"ERR ROLE"}, false};
    }
    IntResult minimum = decode_optional_int(pairs, "min_skill", 0, 99, 0);
    if (!minimum.ok) return {{minimum.error}, false};
    string key = pairs.count("sort") ? pairs.at("sort") : "score";
    if (key != "score" && key != "skill" && key != "age" && key != "fee" && key != "name") {
        return {{"ERR SORT"}, false};
    }
    string order = pairs.count("order") ? pairs.at("order") : "desc";
    if (order != "asc" && order != "desc") return {{"ERR ORDER"}, false};
    IntResult limit = decode_optional_int(pairs, "limit", 0, 100, 3);
    if (!limit.ok) return {{limit.error}, false};
    vector<Player> ranked = shortlist(engine.registry().all(), role, minimum.value,
                                      key, order, limit.value);
    vector<string> lines = {"OK SHORTLIST count=" + to_string(ranked.size())};
    for (const auto& player : ranked) {
        lines.push_back("PLAYER id=" + player.id + " name=" + player.name +
                        " role=" + player.role + " age=" + to_string(player.age) +
                        " skill=" + to_string(player.skill) +
                        " potential=" + to_string(player.potential) +
                        " fee=" + to_string(player.fee) +
                        " score=" + to_string(player.score));
    }
    return {lines, false};
}

static CommandResult handle_report(OperationEngine& engine, const Pairs& pairs) {
    if (!pairs.empty()) return {{"ERR UNKNOWN_ARG"}, false};
    if (!engine.initialized()) return {{"ERR NO_INIT"}, false};
    MetricsSummary summary = evaluate_metrics(engine.registry().all());
    return {{render_report(summary, engine.budget(), engine.slots())}, false};
}

static CommandResult handle_command(OperationEngine& engine, const string& command,
                                    const Pairs& pairs) {
    if (command == "EXIT" || command == "QUIT") {
        if (!pairs.empty()) return {{"ERR UNKNOWN_ARG"}, false};
        return {{}, true};
    }
    if (command == "REPORT") return handle_report(engine, pairs);
    if (!engine.initialized()) {
        if (command == "SIGN" || command == "TRAIN" || command == "RELEASE" ||
            command == "ROLLBACK" || command == "SHORTLIST") {
            return {{"ERR NO_INIT"}, false};
        }
    }
    if (command == "INIT") return {engine.init(pairs), false};
    if (command == "SIGN") return {engine.sign(pairs), false};
    if (command == "TRAIN") return {engine.train(pairs), false};
    if (command == "RELEASE") return {engine.release(pairs), false};
    if (command == "ROLLBACK") return {engine.rollback(pairs), false};
    if (command == "SHORTLIST") return handle_shortlist(engine, pairs);
    return {{"ERR UNKNOWN_CMD"}, false};
}

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        ParsedCommand request = parse_request(line);
        if (request.status == Status::Empty) continue;
        if (request.status == Status::BadArg) {
            cout << request.error << '\n';
            continue;
        }
        CommandResult result = handle_command(engine, request.command, request.pairs);
        for (const auto& output : result.lines) cout << output << '\n';
        if (result.stop) break;
    }
    return 0;
}
