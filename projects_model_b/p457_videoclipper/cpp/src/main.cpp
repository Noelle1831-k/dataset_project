#include "common.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace engine;
using namespace std;

namespace {

struct RouteResult {
    vector<string> lines;
    bool stop;
};

vector<string> handle_register(OperationEngine &engine,
                               const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return {"ERR SYNTAX"};
    }
    string id;
    string source;
    if (!lex::decode_word(tokens[1], id) ||
        !lex::decode_word(tokens[2], source)) {
        return {"ERR ARG"};
    }
    i64 values[4];
    for (int index = 0; index < 4; ++index) {
        if (!lex::decode_i64(tokens[index + 3], values[index])) {
            return {"ERR ARG"};
        }
    }
    return engine.register_clip(
        id, source, values[0], values[1],
        static_cast<int>(values[2]), values[3]
    );
}

vector<string> handle_update(OperationEngine &engine,
                             const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return {"ERR SYNTAX"};
    }
    string id;
    if (!lex::decode_word(tokens[1], id)) {
        return {"ERR ARG"};
    }
    i64 values[4];
    for (int index = 0; index < 4; ++index) {
        if (!lex::decode_i64(tokens[index + 2], values[index])) {
            return {"ERR ARG"};
        }
    }
    return engine.update_clip(
        id, values[0], values[1], static_cast<int>(values[2]), values[3]
    );
}

vector<string> handle_filter(OperationEngine &engine,
                             const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return {"ERR SYNTAX"};
    }
    const string &source = tokens[1];
    string checked_source;
    if (source != "*" && !lex::decode_word(source, checked_source)) {
        return {"ERR ARG"};
    }
    i64 minimum = 0;
    i64 maximum = 0;
    size_t limit = 0;
    if (!lex::decode_i64(tokens[2], minimum) ||
        !lex::decode_i64(tokens[3], maximum) ||
        !lex::decode_limit(tokens[6], limit)) {
        return {"ERR ARG"};
    }
    if (minimum < 0 || maximum < 0) {
        return {"ERR ARG"};
    }
    if (!lex::is_sort_key(tokens[4]) || !lex::is_order(tokens[5])) {
        return {"ERR ARG"};
    }
    if (minimum > maximum) {
        return {"ERR RANGE"};
    }
    FilterQuery query{source, minimum, maximum, tokens[4],
                      tokens[5] == "desc", limit};
    const FilterResult result = select_clips(engine.registry, query);
    return render_filter(result.total, result.rows);
}

RouteResult route(OperationEngine &engine, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "EXIT" || command == "QUIT") {
        return RouteResult{{}, true};
    }
    if (command == "REGISTER") {
        return RouteResult{handle_register(engine, tokens), false};
    }
    if (command == "UPDATE") {
        return RouteResult{handle_update(engine, tokens), false};
    }
    if (command == "REMOVE") {
        if (tokens.size() != 2) return RouteResult{{"ERR SYNTAX"}, false};
        string id;
        if (!lex::decode_word(tokens[1], id)) {
            return RouteResult{{"ERR ARG"}, false};
        }
        return RouteResult{engine.remove_clip(id), false};
    }
    if (command == "ROLLBACK") {
        if (tokens.size() != 2) return RouteResult{{"ERR SYNTAX"}, false};
        i64 revision = 0;
        if (!lex::decode_i64(tokens[1], revision)) {
            return RouteResult{{"ERR ARG"}, false};
        }
        return RouteResult{engine.rollback(revision), false};
    }
    if (command == "FILTER") {
        return RouteResult{handle_filter(engine, tokens), false};
    }
    if (command == "REPORT") {
        if (tokens.size() != 1) return RouteResult{{"ERR SYNTAX"}, false};
        return RouteResult{
            render_report(engine.registry.all_clips()), false
        };
    }
    if (command == "INSPECT") {
        if (tokens.size() != 2) return RouteResult{{"ERR SYNTAX"}, false};
        string id;
        if (!lex::decode_word(tokens[1], id)) {
            return RouteResult{{"ERR ARG"}, false};
        }
        const Clip *clip = engine.registry.get(id);
        if (clip == nullptr) return RouteResult{{"ERR NOT_FOUND"}, false};
        return RouteResult{
            render_inspect(*clip, engine.revision()), false
        };
    }
    return RouteResult{{"ERR UNKNOWN"}, false};
}

}  // namespace

int main(void) {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = lex::split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        const RouteResult result = route(engine, tokens);
        for (const string &output : result.lines) {
            cout << output << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
