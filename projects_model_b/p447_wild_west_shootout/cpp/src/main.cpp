#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct HandleResult {
    vector<string> lines;
    bool stop = false;
};

HandleResult handle_command(const Parsed& parsed, Registry& registry,
                            Journal& journal) {
    const string& command = parsed.command;
    const map<string, string>& args = parsed.args;
    HandleResult result;
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) throw LexError("SYNTAX");
        result.stop = true;
        return result;
    }
    if (command == "REGISTER") {
        lex_require(args, {"id", "name", "role", "hp", "ammo", "acc", "bounty"},
                    {"weapon"});
        Combatant entity = ops_register(registry, journal, args);
        result.lines.push_back("OK REGISTER " + entity.ident + " role="
                               + entity.role + " score="
                               + to_string(entity.score()));
        return result;
    }
    if (command == "ENGAGE") {
        lex_require(args, {"id", "target", "weapon", "shots", "distance"});
        EngageResult duel = ops_engage(registry, journal, args);
        result.lines.push_back("OK ENGAGE " + duel.attacker + "->" + duel.target
                               + " shots=" + to_string(duel.shots)
                               + " hits=" + to_string(duel.hits)
                               + " damage=" + to_string(duel.damage)
                               + " target_hp=" + to_string(duel.targetHp)
                               + " status=" + duel.status);
        return result;
    }
    if (command == "UPDATE") {
        lex_require(args, {"id", "field", "value"});
        UpdateResult update = ops_update(registry, journal, args);
        result.lines.push_back("OK UPDATE " + update.ident + " "
                               + update.field + "=" + update.value);
        return result;
    }
    if (command == "REMOVE") {
        lex_require(args, {"id"});
        string ident = ops_remove(registry, journal, args);
        result.lines.push_back("OK REMOVE " + ident);
        return result;
    }
    if (command == "ROLLBACK") {
        lex_require(args, {"steps"});
        i64 steps = lex_parse_int(dom_read_text(args, "steps"), 1, 100);
        i64 remaining = journal.rollback(steps, registry);
        result.lines.push_back("OK ROLLBACK steps=" + to_string(steps)
                               + " remaining=" + to_string(remaining));
        return result;
    }
    if (command == "FILTER") {
        lex_require(args, {}, {"role", "weapon", "status", "min_hp", "max_hp",
                               "sort", "order", "limit"});
        result.lines = met_filter(srch_filter(registry.all(), args));
        return result;
    }
    if (command == "LEADERBOARD") {
        lex_require(args, {"metric"}, {"limit"});
        string metric = dom_lower(dom_read_text(args, "metric"));
        i64 limit = args.count("limit") != 0
            ? lex_parse_int(args.at("limit"), 1, 50) : 5;
        result.lines = met_leaderboard(
            metric, srch_leaderboard(registry.all(), metric, limit));
        return result;
    }
    throw LexError("CMD");
}

}  // namespace

int engine::run_cli() {
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        try {
            Parsed parsed = lex_command(line);
            if (!parsed.actionable) continue;
            HandleResult result = handle_command(parsed, registry, journal);
            for (const string& output : result.lines) {
                cout << output << '\n';
            }
            if (result.stop) break;
        } catch (const Error& error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception&) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}

int main() {
    return engine::run_cli();
}
