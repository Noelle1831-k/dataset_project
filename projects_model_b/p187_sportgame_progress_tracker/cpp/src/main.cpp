#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Outcome failure(const string &code) {
    Outcome result;
    result.ok = false;
    result.error = code;
    return result;
}

class CommandRouter {
public:
    CommandRouter() : operations_(registry_, journal_), ranking_(registry_) {}

    Outcome handle(const ParsedCommand &command) {
        try {
            if (command.name == "EXIT" || command.name == "QUIT") {
                requireExact(command.params, {});
                Outcome result;
                result.stop = true;
                return result;
            }
            if (command.name == "REPORT") {
                return report(command.params);
            }
            if (command.name == "RANK") {
                return rank(command.params);
            }
            if (command.name == "REGISTER" || command.name == "LOG"
                || command.name == "UPDATE" || command.name == "REMOVE"
                || command.name == "ROLLBACK") {
                return mutate(command.name, command.params);
            }
            return failure("UNKNOWN_CMD");
        } catch (const EngineError &error) {
            return failure(error.code);
        }
    }

private:
    Outcome mutate(const string &name, const Params &params) {
        if (name == "REGISTER") {
            requireExact(params, {"athlete", "sport"});
            Params clean;
            clean["athlete"] = readId(params.at("athlete"));
            clean["sport"] = validateSport(params.at("sport"));
            return operations_.applyRegister(clean);
        }
        if (name == "LOG" || name == "UPDATE") {
            requireExact(params, {"athlete", "game", "score", "minutes"});
            Params clean;
            clean["athlete"] = readId(params.at("athlete"));
            clean["game"] = readId(params.at("game"));
            clean["score"] = to_string(readBounded(params.at("score"), 0, 1000));
            clean["minutes"] = to_string(readBounded(params.at("minutes"), 1, 600));
            return name == "LOG" ? operations_.applyLog(clean)
                                 : operations_.applyUpdate(clean);
        }
        if (name == "REMOVE") {
            requireExact(params, {"athlete", "game"});
            Params clean;
            clean["athlete"] = readId(params.at("athlete"));
            clean["game"] = readId(params.at("game"));
            return operations_.applyRemove(clean);
        }
        requireExact(params, {"steps"});
        Params clean;
        clean["steps"] = to_string(readBounded(params.at("steps"), 1, 100));
        return operations_.applyRollback(clean);
    }

    Outcome report(const Params &params) {
        requireExact(params, {"athlete"});
        Athlete &athlete = registry_.lookup(readId(params.at("athlete")));
        ReportStats stats = metrics_.calculate(athlete.records);
        Outcome result;
        result.lines.push_back(metrics_.formatReport(athlete, stats));
        return result;
    }

    Outcome rank(const Params &params) {
        requireOptional(params, {"sport"}, {"limit"});
        const string sport = validateSport(params.at("sport"));
        const i64 limit = readBounded(
            params.count("limit") > 0 ? params.at("limit") : string("3"), 1, 20);
        RankingResult ranked = ranking_.leaderboard(sport, limit);
        Outcome result;
        result.lines = metrics_.formatRank(sport, ranked);
        return result;
    }

    Registry registry_;
    JournalLog journal_;
    OperationEngine operations_;
    RankingService ranking_;
    MetricsCalculator metrics_;
};

} // namespace

int main() {
    CommandRouter router;
    string line;
    while (getline(cin, line)) {
        ParsedCommand command;
        try {
            if (!parseLine(line, command)) {
                continue;
            }
        } catch (const EngineError &error) {
            cout << "ERR " << error.code << "\n";
            continue;
        }
        Outcome result = router.handle(command);
        for (const string &output : result.lines) {
            cout << output << "\n";
        }
        if (!result.error.empty()) {
            cout << "ERR " << result.error << "\n";
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
