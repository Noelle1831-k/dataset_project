#include "common.hpp"

#include <functional>

using namespace std;
using namespace engine;

namespace {

const vector<string> kFilterKeys = {"id", "species", "min_score", "max_score",
                                    "sort", "order", "limit"};
const vector<string> kLeaderboardKeys = {"k"};
const vector<string> kStatsKeys = {"species"};
constexpr i64 kScoreCeiling = 1000000000;

string trim_line(const string &raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin])) != 0) {
        ++begin;
    }
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1])) != 0) {
        --end;
    }
    return raw.substr(begin, end - begin);
}

vector<string> handle_filter(OperationEngine &engine, const Fields &fields) {
    require_keys(fields, kFilterKeys);
    FilterOptions options;
    opt_text(fields, "id", &options.cid);
    opt_text(fields, "species", &options.species);
    i64 value = 0;
    if (opt_int(fields, "min_score", 0, kScoreCeiling, &value)) {
        options.has_min = true;
        options.min_score = value;
    }
    if (opt_int(fields, "max_score", 0, kScoreCeiling, &value)) {
        options.has_max = true;
        options.max_score = value;
    }
    string sort_key = "score";
    string order = "desc";
    opt_text(fields, "sort", &sort_key);
    opt_text(fields, "order", &order);
    i64 limit = 0;
    opt_int(fields, "limit", 0, 100, &limit);
    if (!options.cid.empty() && !token_ok(options.cid)) {
        throw ProtocolError("ARG");
    }
    if (!options.species.empty() && !species_known(options.species)) {
        throw ProtocolError("ARG");
    }
    if (!sort_key_known(sort_key) || (order != "asc" && order != "desc")) {
        throw ProtocolError("ARG");
    }
    options.sort_key = sort_key;
    options.descending = order == "desc";
    options.limit = limit;
    vector<Creature> population = engine.registry().all();
    vector<const Creature *> rows = select(population, options);
    return render_filter(rows);
}

vector<string> handle_leaderboard(OperationEngine &engine, const Fields &fields) {
    require_keys(fields, kLeaderboardKeys);
    i64 k = demand_int(fields, "k", 1, 50);
    vector<Creature> population = engine.registry().all();
    vector<const Creature *> rows = leaderboard(population, k);
    return render_leaderboard(rows);
}

vector<string> handle_stats(OperationEngine &engine, const Fields &fields) {
    require_keys(fields, kStatsKeys);
    string species;
    bool scoped = opt_text(fields, "species", &species);
    if (scoped && !species_known(species)) {
        throw ProtocolError("ARG");
    }
    vector<Creature> population = engine.registry().all();
    if (scoped) {
        vector<Creature> filtered;
        for (const Creature &creature : population) {
            if (creature.species == species) {
                filtered.push_back(creature);
            }
        }
        population = filtered;
    }
    Stats stats = evaluate_metrics(population);
    return {render_stats(stats, count_species(population))};
}

}  // namespace

int engine::run_cli(istream &input, ostream &output) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    map<string, function<vector<string>(const Fields &)>> table;
    table["CREATE"] = [&engine](const Fields &fields) { return engine.create(fields); };
    table["EVOLVE"] = [&engine](const Fields &fields) { return engine.evolve(fields); };
    table["REMOVE"] = [&engine](const Fields &fields) { return engine.remove(fields); };
    table["ROLLBACK"] = [&engine](const Fields &fields) { return engine.rollback(fields); };
    table["FILTER"] = [&engine](const Fields &fields) { return handle_filter(engine, fields); };
    table["LEADERBOARD"] = [&engine](const Fields &fields) { return handle_leaderboard(engine, fields); };
    table["STATS"] = [&engine](const Fields &fields) { return handle_stats(engine, fields); };
    vector<string> outputs;
    string raw;
    while (getline(input, raw)) {
        string line = trim_line(raw);
        if (line.empty()) {
            continue;
        }
        if (line.size() > MAX_LINE) {
            outputs.push_back("ERR SYNTAX");
            continue;
        }
        try {
            ParsedLine parsed = parse_line(line);
            if (parsed.verb == "EXIT" || parsed.verb == "QUIT") {
                break;
            }
            auto handler = table.find(parsed.verb);
            if (handler == table.end()) {
                outputs.push_back("ERR SYNTAX");
                continue;
            }
            vector<string> lines = handler->second(parsed.fields);
            for (const string &entry : lines) {
                outputs.push_back(entry);
            }
        } catch (const ProtocolError &error) {
            outputs.push_back("ERR " + error.code());
        } catch (const exception &) {
            outputs.push_back("ERR ARG");
        }
    }
    for (const string &entry : outputs) {
        output << entry << "\n";
    }
    return 0;
}

int main() {
    return engine::run_cli(std::cin, std::cout);
}
