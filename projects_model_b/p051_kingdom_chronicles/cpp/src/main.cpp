#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct Result {
    vector<string> lines;
    bool stop = false;
};

vector<string> handle_found(OperationEngine &engine, const map<string, string> &mapping) {
    require_keys(mapping, {"id", "house", "gold", "grain"}, {"id", "house", "gold", "grain"});
    string kid = decode_id(mapping.at("id"));
    string house = decode_house(mapping.at("house"));
    i64 gold = decode_int(mapping.at("gold"), 0, MAX_RESOURCE);
    i64 grain = decode_int(mapping.at("grain"), 0, MAX_RESOURCE);
    return engine.found(kid, house, gold, grain);
}

vector<string> handle_develop(OperationEngine &engine, const map<string, string> &mapping) {
    require_keys(mapping, {"id", "asset"}, {"id", "asset"});
    string kid = decode_id(mapping.at("id"));
    string asset = decode_asset(mapping.at("asset"));
    return engine.develop(kid, asset);
}

vector<string> handle_recruit(OperationEngine &engine, const map<string, string> &mapping) {
    require_keys(mapping, {"id", "troops"}, {"id", "troops"});
    string kid = decode_id(mapping.at("id"));
    i64 troops = decode_int(mapping.at("troops"), 1, MAX_TROOPS);
    return engine.recruit(kid, troops);
}

vector<string> handle_march(OperationEngine &engine, const map<string, string> &mapping) {
    require_keys(mapping, {"id", "target", "troops"}, {"id", "target", "troops"});
    string kid = decode_id(mapping.at("id"));
    i64 troops = decode_int(mapping.at("troops"), 1, MAX_TROOPS);
    auto territory = parse_territory(mapping.at("target"));
    return engine.march(kid, territory.first, territory.second, troops);
}

vector<string> handle_rollback(Registry &registry, Journal &journal,
                               const map<string, string> &mapping) {
    require_keys(mapping, {"steps"}, {"steps"});
    i64 steps = decode_int(mapping.at("steps"), 1, MAX_RESOURCE);
    auto outcome = journal.rollback(registry, steps);
    return {"OK ROLLBACK restored=" + to_string(outcome.first) +
            " turn=" + to_string(outcome.second)};
}

vector<string> handle_rank(Registry &registry, const map<string, string> &mapping) {
    require_keys(mapping, {"k"}, {"k", "by", "min", "max"});
    i64 k = decode_int(mapping.at("k"), 1, 1000);
    string field = "score";
    auto by = mapping.find("by");
    if (by != mapping.end()) {
        field = by->second;
        transform(field.begin(), field.end(), field.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    }
    if (field != "score" && field != "troops" && field != "gold") {
        throw EngineError("RANGE");
    }
    i64 low = 0;
    auto min = mapping.find("min");
    if (min != mapping.end()) {
        low = decode_int(min->second, 0, MAX_RESOURCE);
    }
    i64 high = MAX_QUERY;
    auto max = mapping.find("max");
    if (max != mapping.end()) {
        high = decode_int(max->second, 0, MAX_QUERY);
    }
    if (low > high) {
        throw EngineError("RANGE");
    }
    return leaderboard(registry, field, k, low, high);
}

vector<string> handle_report(Registry &registry, Journal &journal,
                             const map<string, string> &mapping) {
    require_keys(mapping, {}, {"id"});
    auto id = mapping.find("id");
    if (id != mapping.end()) {
        string kid = decode_id(id->second);
        const Kingdom *kingdom = registry.get(kid);
        if (kingdom == nullptr) {
            throw EngineError("NOT_FOUND");
        }
        return {format_kingdom(*kingdom), format_assets(*kingdom)};
    }
    vector<i64> scores;
    for (Kingdom *kingdom : registry.all()) {
        scores.push_back(kingdom->score());
    }
    return global_report(registry, journal, scores);
}

Result dispatch(OperationEngine &engine, Registry &registry, Journal &journal, const string &line) {
    vector<string> words = split_line(line);
    if (words.empty()) {
        return Result{};
    }
    if (!is_command_word(words[0])) {
        throw EngineError("SYNTAX");
    }
    string command = words[0];
    transform(command.begin(), command.end(), command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (command == "EXIT" || command == "QUIT") {
        if (words.size() > 1) {
            throw EngineError("SYNTAX");
        }
        Result stop;
        stop.stop = true;
        return stop;
    }
    vector<string> tokens(words.begin() + 1, words.end());
    map<string, string> mapping = pair_map(split_pairs(tokens));
    if (command == "FOUND") {
        return Result{handle_found(engine, mapping), false};
    }
    if (command == "DEVELOP") {
        return Result{handle_develop(engine, mapping), false};
    }
    if (command == "RECRUIT") {
        return Result{handle_recruit(engine, mapping), false};
    }
    if (command == "MARCH") {
        return Result{handle_march(engine, mapping), false};
    }
    if (command == "ROLLBACK") {
        return Result{handle_rollback(registry, journal, mapping), false};
    }
    if (command == "RANK") {
        return Result{handle_rank(registry, mapping), false};
    }
    if (command == "REPORT") {
        return Result{handle_report(registry, journal, mapping), false};
    }
    throw EngineError("SYNTAX");
}

vector<string> run(istream &input) {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    vector<string> output;
    string line;
    while (getline(input, line)) {
        Result result;
        try {
            result = dispatch(engine, registry, journal, line);
        } catch (const EngineError &error) {
            output.push_back("ERR " + error.code);
            continue;
        } catch (...) {
            output.push_back("ERR SYNTAX");
            continue;
        }
        output.insert(output.end(), result.lines.begin(), result.lines.end());
        if (result.stop) {
            break;
        }
    }
    return output;
}

}  // namespace

int main() {
    vector<string> output = run(cin);
    for (const string &line : output) {
        cout << line << '\n';
    }
    return 0;
}
