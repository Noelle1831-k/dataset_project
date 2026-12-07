#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

void emit(const string &line) {
    cout << line << '\n';
}

void fail(Status status) {
    cout << "ERR " << status_text(status) << '\n';
}

bool handle_init(const vector<string> &args, Engine &engine, Journal &journal) {
    if (args.size() != 1) {
        fail(Status::Syntax);
        return false;
    }
    i64 budget = 0;
    if (lex_parse_int(args[0], 0, 1000000, budget) != Status::Ok) {
        fail(Status::Range);
        return false;
    }
    engine.init(budget);
    journal.reset(engine);
    emit("OK INIT budget=" + to_string(budget));
    return false;
}

bool handle_node(const vector<string> &args, Engine &engine, Journal &journal) {
    if (args.size() != 5) {
        fail(Status::Syntax);
        return false;
    }
    string id;
    i64 tier = 0;
    i64 cost = 0;
    i64 max_rank = 0;
    string prereq;
    Status id_status = lex_parse_id(args[0], id);
    Status tier_status = lex_parse_int(args[1], 1, 5, tier);
    Status cost_status = lex_parse_int(args[2], 1, 999, cost);
    Status rank_status = lex_parse_int(args[3], 1, 9, max_rank);
    Status prereq_status = Status::Ok;
    if (args[4] != "NONE" && args[4] != "-") {
        prereq_status = lex_parse_id(args[4], prereq);
    }
    if (id_status != Status::Ok || prereq_status != Status::Ok) {
        fail(Status::Syntax);
        return false;
    }
    if (tier_status != Status::Ok || cost_status != Status::Ok ||
        rank_status != Status::Ok) {
        fail(Status::Range);
        return false;
    }
    Status status = engine.register_node(id, static_cast<int>(tier), cost,
                                         static_cast<int>(max_rank), prereq);
    if (status != Status::Ok) {
        fail(status);
        return false;
    }
    journal.record(engine);
    emit("OK NODE id=" + id + " tier=" + to_string(tier) + " cost=" +
         to_string(cost) + " max=" + to_string(max_rank) + " prereq=" +
         (prereq.empty() ? "NONE" : prereq));
    return false;
}

bool handle_rank_change(const vector<string> &args, Engine &engine,
                        Journal &journal, bool learning) {
    if (args.size() != 2) {
        fail(Status::Syntax);
        return false;
    }
    string id;
    i64 ranks = 0;
    Status id_status = lex_parse_id(args[0], id);
    if (id_status != Status::Ok) {
        fail(Status::Syntax);
        return false;
    }
    if (lex_parse_int(args[1], 1, 9, ranks) != Status::Ok) {
        fail(Status::Range);
        return false;
    }
    Status status = learning ? engine.learn(id, static_cast<int>(ranks))
                             : engine.unlearn(id, static_cast<int>(ranks));
    if (status != Status::Ok) {
        fail(status);
        return false;
    }
    journal.record(engine);
    const Node *node = engine.registry().find(id);
    emit("OK " + string(learning ? "LEARN" : "UNLEARN") + " id=" + id +
         " ranks=" + to_string(ranks) + " total=" + to_string(node->ranks) +
         " spent=" + to_string(engine.registry().total_spent()) +
         " left=" + to_string(engine.remaining()));
    return false;
}

bool handle_filter(const vector<string> &args, Engine &engine) {
    string tier_raw;
    string state_raw;
    bool first = lex_decode_pair(args[1], "tier", tier_raw) &&
                 lex_decode_pair(args[2], "state", state_raw);
    if (!first) {
        bool second = lex_decode_pair(args[2], "tier", tier_raw) &&
                      lex_decode_pair(args[1], "state", state_raw);
        if (!second) {
            fail(Status::Syntax);
            return false;
        }
    }
    bool tier_all = tier_raw == "all";
    i64 tier = 0;
    if (!tier_all && lex_parse_int(tier_raw, 1, 5, tier) != Status::Ok) {
        fail(Status::Range);
        return false;
    }
    string state;
    if (lex_parse_state(state_raw, state) != Status::Ok) {
        fail(Status::Syntax);
        return false;
    }
    vector<Node> selected = srch_filter(engine, static_cast<int>(tier), tier_all, state);
    emit("OK FILTER count=" + to_string(selected.size()) + " tier=" + tier_raw +
         " state=" + state);
    for (const Node &node : selected) {
        emit("ITEM id=" + node.id + " tier=" + to_string(node.tier) + " cost=" +
             to_string(node.cost) + " max=" + to_string(node.max_rank) + " ranks=" +
             to_string(node.ranks) + " status=" + engine.node_status(node) +
             " score=" + to_string(dom_score(node)));
    }
    return false;
}

bool handle_query(const vector<string> &args, Engine &engine) {
    if (args.size() == 2 && args[0] == "NODE") {
        string id;
        if (lex_parse_id(args[1], id) != Status::Ok) {
            fail(Status::Syntax);
            return false;
        }
        const Node *node = engine.registry().find(id);
        if (node == nullptr) {
            fail(Status::NotFound);
            return false;
        }
        emit("OK " + met_render_node(*node, engine.node_status(*node),
                                     engine.missing_ranks(*node)));
        return false;
    }
    if (args.size() == 2 && args[0] == "TOP") {
        i64 limit = 0;
        if (lex_parse_int(args[1], 1, 1000, limit) != Status::Ok) {
            fail(Status::Range);
            return false;
        }
        vector<Node> ranked = srch_top(engine, limit);
        emit("OK TOP count=" + to_string(ranked.size()) + " k=" + to_string(limit));
        for (size_t i = 0; i < ranked.size(); ++i) {
            const Node &node = ranked[i];
            emit("RANK pos=" + to_string(i + 1) + " id=" + node.id + " score=" +
                 to_string(dom_score(node)) + " ranks=" + to_string(node.ranks) +
                 " tier=" + to_string(node.tier) + " cost=" + to_string(node.cost));
        }
        return false;
    }
    if (args.size() == 3 && args[0] == "FILTER") {
        return handle_filter(args, engine);
    }
    fail(Status::Syntax);
    return false;
}

bool handle_rollback(const vector<string> &args, Engine &engine, Journal &journal) {
    if (args.size() != 1) {
        fail(Status::Syntax);
        return false;
    }
    i64 steps = 0;
    if (lex_parse_int(args[0], 1, 100000, steps) != Status::Ok) {
        fail(Status::Range);
        return false;
    }
    if (!journal.has_baseline()) {
        fail(Status::State);
        return false;
    }
    Status status = journal.rollback(engine, steps);
    if (status != Status::Ok) {
        fail(status);
        return false;
    }
    emit("OK ROLLBACK steps=" + to_string(steps) + " nodes=" +
         to_string(engine.registry().nodes().size()) + " spent=" +
         to_string(engine.registry().total_spent()) + " left=" +
         to_string(engine.remaining()));
    return false;
}

bool dispatch(const vector<string> &tokens, Engine &engine, Journal &journal) {
    const string &command = tokens[0];
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) {
            fail(Status::Syntax);
            return false;
        }
        return true;
    }
    if (command == "INIT") {
        vector<string> args(tokens.begin() + 1, tokens.end());
        return handle_init(args, engine, journal);
    }
    bool known = command == "NODE" || command == "LEARN" || command == "UNLEARN" ||
                 command == "ROLLBACK" || command == "QUERY" || command == "REPORT";
    if (!known) {
        fail(Status::Command);
        return false;
    }
    if (!engine.is_ready()) {
        fail(Status::State);
        return false;
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "NODE") {
        return handle_node(args, engine, journal);
    }
    if (command == "LEARN") {
        return handle_rank_change(args, engine, journal, true);
    }
    if (command == "UNLEARN") {
        return handle_rank_change(args, engine, journal, false);
    }
    if (command == "ROLLBACK") {
        return handle_rollback(args, engine, journal);
    }
    if (command == "QUERY") {
        return handle_query(args, engine);
    }
    if (!args.empty()) {
        fail(Status::Syntax);
        return false;
    }
    emit("OK " + met_render_report(met_calculate(engine)));
    return false;
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Engine engine;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_split(line);
        if (tokens.empty()) {
            continue;
        }
        if (dispatch(tokens, engine, journal)) {
            break;
        }
    }
    return 0;
}
