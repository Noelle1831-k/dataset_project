#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::OperationEngine::init(const Fields &fields) {
    if (!lex_keys(fields, {"budget", "target"})) return {"ERR BAD_ARG"};
    i64 budget = 0;
    i64 target = 0;
    if (!lex_int(fields.at("budget"), 100, 100000, budget)) return {"ERR BAD_ARG"};
    if (!lex_int(fields.at("target"), 1, 500, target)) return {"ERR BAD_ARG"};
    registry_.clear();
    journal_.clear();
    budget_ = budget;
    target_ = target;
    active_ = true;
    return {"OK INIT budget=" + to_string(budget_) + " target=" + to_string(target_)};
}

vector<string> engine::OperationEngine::register_player(const Fields &fields) {
    if (!active_) return {"ERR NO_SESSION"};
    if (!lex_keys(fields, {"id", "role", "pos", "res"}, {"goal"})) return {"ERR BAD_ARG"};
    i64 role = 0;
    i64 pos = 0;
    i64 res = 0;
    i64 goal = 0;
    string goal_text = fields.find("goal") == fields.end() ? "0" : fields.at("goal");
    if (!lex_id(fields.at("id"))) return {"ERR BAD_ARG"};
    if (!lex_int(fields.at("role"), 1, 4, role)) return {"ERR BAD_ARG"};
    if (!lex_int(fields.at("pos"), 0, 23, pos)) return {"ERR BAD_ARG"};
    if (!lex_int(fields.at("res"), 0, 1000, res)) return {"ERR BAD_ARG"};
    if (!lex_int(goal_text, 0, 100, goal)) return {"ERR BAD_ARG"};
    optional<Player> player = dom_make(fields.at("id"), static_cast<int>(role),
                                       static_cast<int>(pos), static_cast<int>(res),
                                       static_cast<int>(goal));
    if (!player.has_value()) return {"ERR BAD_ARG"};
    if (registry_.find(player->ident) != nullptr) return {"ERR EXISTS"};
    if (registry_.count() >= CAPACITY) return {"ERR CAPACITY"};
    if (registry_.total_resources() + player->res > budget_) return {"ERR BUDGET"};
    registry_.add(*player);
    journal_.log("REGISTER", nullopt, *player);
    return {"OK REGISTER id=" + player->ident + " score=" +
            to_string(dom_score(*player, target_)) + " status=" + dom_status(*player, target_)};
}

vector<string> engine::OperationEngine::update(const Fields &fields) {
    if (!active_) return {"ERR NO_SESSION"};
    if (!lex_keys(fields, {"id"}, {"pos", "res", "goal"})) return {"ERR BAD_ARG"};
    const Player *found = registry_.find(fields.at("id"));
    if (found == nullptr) return {"ERR NOT_FOUND"};
    if (fields.size() == 1) return {"ERR BAD_ARG"};
    Player previous = *found;
    int pos = previous.pos;
    int res = previous.res;
    int goal = previous.goal;
    i64 value = 0;
    if (fields.find("pos") != fields.end()) {
        if (!lex_int(fields.at("pos"), 0, 23, value)) return {"ERR BAD_ARG"};
        pos = static_cast<int>(value);
    }
    if (fields.find("res") != fields.end()) {
        if (!lex_int(fields.at("res"), 0, 1000, value)) return {"ERR BAD_ARG"};
        res = static_cast<int>(value);
    }
    if (fields.find("goal") != fields.end()) {
        if (!lex_int(fields.at("goal"), 0, 100, value)) return {"ERR BAD_ARG"};
        goal = static_cast<int>(value);
    }
    Player candidate = dom_changed(previous, pos, res, goal);
    if (registry_.total_resources() + candidate.res - previous.res > budget_) {
        return {"ERR BUDGET"};
    }
    registry_.put(candidate);
    journal_.log("UPDATE", previous, candidate);
    return {"OK UPDATE id=" + candidate.ident + " score=" +
            to_string(dom_score(candidate, target_)) + " status=" + dom_status(candidate, target_)};
}

vector<string> engine::OperationEngine::remove(const Fields &fields) {
    if (!active_) return {"ERR NO_SESSION"};
    if (!lex_keys(fields, {"id"})) return {"ERR BAD_ARG"};
    const Player *found = registry_.find(fields.at("id"));
    if (found == nullptr) return {"ERR NOT_FOUND"};
    Player saved = *found;
    registry_.remove(saved.ident);
    journal_.log("REMOVE", saved, nullopt);
    return {"OK REMOVE id=" + saved.ident + " remaining=" + to_string(registry_.count())};
}

vector<string> engine::OperationEngine::evaluate(const Fields &fields) {
    if (!active_) return {"ERR NO_SESSION"};
    if (!lex_keys(fields, {"id"})) return {"ERR BAD_ARG"};
    const Player *player = registry_.find(fields.at("id"));
    if (player == nullptr) return {"ERR NOT_FOUND"};
    Advice advice = dom_advise(*player, target_);
    return {"EVAL id=" + player->ident + " score=" + to_string(dom_score(*player, target_)) +
            " status=" + dom_status(*player, target_) + " action=" + advice.action +
            " reason=" + advice.reason};
}

vector<string> engine::OperationEngine::rollback(const Fields &fields) {
    if (!active_) return {"ERR NO_SESSION"};
    if (!lex_keys(fields, {"steps"})) return {"ERR BAD_ARG"};
    i64 steps = 0;
    if (!lex_int(fields.at("steps"), 1, 100, steps)) return {"ERR BAD_ARG"};
    int restored = journal_.rollback(registry_, static_cast<int>(steps));
    if (restored == 0) return {"ERR JOURNAL_EMPTY"};
    return {"OK ROLLBACK steps=" + to_string(steps) + " restored=" + to_string(restored) +
            " count=" + to_string(registry_.count())};
}

vector<string> engine::OperationEngine::leaderboard(const Fields &fields) {
    if (!active_) return {"ERR NO_SESSION"};
    if (!lex_keys(fields, {"k"}, {"role", "min_score"})) return {"ERR BAD_ARG"};
    i64 limit = 0;
    if (!lex_int(fields.at("k"), 1, 20, limit)) return {"ERR BAD_ARG"};
    optional<int> role;
    if (fields.find("role") != fields.end()) {
        i64 value = 0;
        if (!lex_int(fields.at("role"), 1, 4, value)) return {"ERR BAD_ARG"};
        role = static_cast<int>(value);
    }
    i64 minimum = 0;
    if (fields.find("min_score") != fields.end()) {
        if (!lex_int(fields.at("min_score"), 0, 9999, minimum)) return {"ERR BAD_ARG"};
    }
    BoardResult board = srch_top_k(registry_.values(), target_, static_cast<int>(limit),
                                   role, minimum);
    Summary summary = met_summarize(board, registry_.total_resources(), budget_);
    vector<string> lines;
    lines.push_back(met_header(board.total, static_cast<int>(board.ranked.size()), summary));
    vector<string> rows = met_rows(board.ranked, target_);
    lines.insert(lines.end(), rows.begin(), rows.end());
    return lines;
}

namespace engine {
vector<string> ops_route(OperationEngine &engine, const string &command, const Fields &fields) {
    if (command == "INIT") return engine.init(fields);
    if (command == "REGISTER") return engine.register_player(fields);
    if (command == "UPDATE") return engine.update(fields);
    if (command == "REMOVE") return engine.remove(fields);
    if (command == "EVAL") return engine.evaluate(fields);
    if (command == "ROLLBACK") return engine.rollback(fields);
    if (command == "LEADERBOARD") return engine.leaderboard(fields);
    return {"ERR UNKNOWN_CMD"};
}
} // namespace engine


