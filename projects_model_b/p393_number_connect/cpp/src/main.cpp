#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

static Result bad_syntax() {
    return Result{false, {ST_BAD_ARG}};
}

static Result bad_range() {
    return Result{false, {ST_RANGE}};
}

static Result route(OperationEngine& engine, const vector<string>& tokens, bool& stop) {
    stop = false;
    string word = command_of(tokens);
    if (word == "EXIT" || word == "QUIT") {
        stop = true;
        return Result{true, {}};
    }
    if (word == "INIT") {
        if (!arity_ok(tokens, 2)) return bad_syntax();
        i64 cap = 0;
        if (!parse_i64(tokens[1], cap) || !in_bounds(cap, ArgKind::Cap)) return bad_range();
        return engine.do_init(cap);
    }
    if (word == "ADD") {
        if (!arity_ok(tokens, 5)) return bad_syntax();
        vector<i64> args;
        if (!decode_args(tokens, {ArgKind::Id, ArgKind::Num, ArgKind::Pos, ArgKind::Pos}, args)) {
            return bad_range();
        }
        return engine.do_add(args[0], args[1], args[2], args[3]);
    }
    if (word == "LINK") {
        if (!arity_ok(tokens, 3)) return bad_syntax();
        vector<i64> args;
        if (!decode_args(tokens, {ArgKind::Id, ArgKind::Id}, args)) return bad_range();
        return engine.do_link(args[0], args[1]);
    }
    if (word == "UNDO") {
        if (!arity_ok(tokens, 2)) return bad_syntax();
        i64 count = 0;
        if (!parse_i64(tokens[1], count) || !in_bounds(count, ArgKind::Undo)) return bad_range();
        return engine.do_undo(count);
    }
    if (word == "FILTER") {
        if (!arity_ok(tokens, 4)) return bad_syntax();
        vector<i64> args;
        if (!decode_args(tokens, {ArgKind::Num, ArgKind::Num, ArgKind::MinLen}, args)) {
            return bad_range();
        }
        if (args[0] > args[1]) return bad_range();
        vector<const Path*> hits = select_window(engine.reg.paths, args[0], args[1], args[2]);
        vector<string> lines;
        lines.push_back("OK FILTER " + to_string(hits.size()));
        for (const string& row : render_rows(hits)) lines.push_back(row);
        return Result{true, lines};
    }
    if (word == "RANK") {
        if (!arity_ok(tokens, 2)) return bad_syntax();
        i64 k = 0;
        if (!parse_i64(tokens[1], k) || !in_bounds(k, ArgKind::K)) return bad_range();
        if (engine.reg.paths.empty()) return Result{false, {ST_EMPTY}};
        vector<const Path*> top = top_ranked(engine.reg.paths, k);
        vector<string> lines;
        lines.push_back("OK RANK " + to_string(top.size()));
        for (const string& row : render_rows(top)) lines.push_back(row);
        return Result{true, lines};
    }
    if (word == "STATS") {
        if (!arity_ok(tokens, 1)) return bad_syntax();
        Summary roll = summarize(engine.reg.paths);
        vector<string> lines;
        lines.push_back("OK STATS tiles=" + to_string(engine.reg.tiles.size()) +
                        " paths=" + to_string(roll.paths) + " links=" + to_string(engine.reg.links));
        lines.push_back("mean=" + to_string(roll.mean) + " median=" + to_string(roll.median) +
                        " p90=" + to_string(roll.p90) + " best=" + to_string(roll.best));
        return Result{true, lines};
    }
    if (word == "INSPECT") {
        if (!arity_ok(tokens, 2)) return bad_syntax();
        i64 tid = 0;
        if (!parse_i64(tokens[1], tid) || !in_bounds(tid, ArgKind::Id)) return bad_range();
        return engine.do_inspect(tid);
    }
    return bad_syntax();
}

int run() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        bool stop = false;
        Result result = route(engine, tokens, stop);
        for (const string& out : result.lines) {
            cout << out << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run();
}
