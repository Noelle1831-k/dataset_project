#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
vector<string> handle_rollback(const Fields &fields, Registry &registry,
                               Journal &journal) {
    if (!lex_only_keys(fields, {"steps"})) {
        return {"ERR SYNTAX"};
    }
    i64 steps = 0;
    if (!lex_decode_uint(fields.at("steps"), steps)) {
        return {"ERR ARG"};
    }
    if (steps < 1 || steps > 64) {
        return {"ERR RANGE"};
    }
    i64 actual = 0;
    i64 remaining = 0;
    if (!journal.rollback(registry, steps, actual, remaining)) {
        return {"ERR EMPTY"};
    }
    return {"OK ROLLBACK steps=" + to_string(actual) + " depth=" +
            to_string(remaining)};
}

vector<string> dispatch(const string &command, const Fields &fields,
                        Registry &registry, Journal &journal,
                        OperationEngine &engine) {
    if (command == "REGISTER") {
        return engine.apply_register(fields);
    }
    if (command == "FIND") {
        return engine.apply_find(fields);
    }
    if (command == "ANALYZE") {
        return engine.apply_analyze(fields);
    }
    if (command == "REMOVE") {
        return engine.apply_remove(fields);
    }
    if (command == "FILTER") {
        if (!lex_only_keys(fields, {}, {"modality", "region", "status",
                                        "minScore", "maxScore"})) {
            return {"ERR SYNTAX"};
        }
        return srch_filter(registry, fields);
    }
    if (command == "LEADERBOARD") {
        if (!lex_only_keys(fields, {"top"}, {"modality", "region"})) {
            return {"ERR SYNTAX"};
        }
        i64 top = 0;
        if (!lex_decode_uint(fields.at("top"), top)) {
            return {"ERR ARG"};
        }
        if (top < 1 || top > 20) {
            return {"ERR RANGE"};
        }
        Fields extra;
        for (const string &key : {"modality", "region"}) {
            auto found = fields.find(key);
            if (found != fields.end()) {
                extra[key] = found->second;
            }
        }
        return srch_leaderboard(registry, top, extra);
    }
    if (command == "ROLLBACK") {
        return handle_rollback(fields, registry, journal);
    }
    if (command == "INSPECT" || command == "REPORT") {
        if (!lex_only_keys(fields, {"id"})) {
            return {"ERR SYNTAX"};
        }
        string ident;
        if (!lex_decode_id(fields.at("id"), ident)) {
            return {"ERR ARG"};
        }
        Study *study = registry.get(ident);
        if (study == nullptr) {
            return {"ERR NOT_FOUND"};
        }
        if (command == "REPORT" && !study->analyzed) {
            return {"ERR STATE"};
        }
        return command == "REPORT" ? met_report(*study) : met_inspect(*study);
    }
    return {"ERR SYNTAX"};
}

void run() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens.front();
        for (char &ch : command) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        if (command == "EXIT" || command == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            cout << "ERR SYNTAX\n";
            continue;
        }
        Fields fields;
        vector<string> output;
        if (!lex_parse_fields(tokens, 1, fields)) {
            output = {"ERR SYNTAX"};
        } else {
            output = dispatch(command, fields, registry, journal, engine);
        }
        for (const string &message : output) {
            cout << message << '\n';
        }
    }
}
}  // namespace

int main() {
    ios::sync_with_stdio(false);
    run();
    return 0;
}
