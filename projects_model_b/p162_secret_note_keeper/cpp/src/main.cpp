#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const string BAD_ERR = "ERR BAD_ARG";

bool valid_notebook(const string &token) {
    return token == "*" || lexer::token_ok(token, MAX_NOTEBOOK);
}

vector<string> handle_find(Registry &registry, const vector<string> &args) {
    i64 min_priority = 0;
    i64 limit_value = 0;
    if (!lexer::decode_int(args[1], min_priority) ||
        !lexer::decode_int(args[3], limit_value)) {
        return {BAD_ERR};
    }
    if (!valid_notebook(args[0]) || !domain::is_sort(args[2])) {
        return {BAD_ERR};
    }
    if (min_priority < MIN_PRIORITY || min_priority > MAX_PRIORITY ||
        limit_value < 1 || limit_value > 100) {
        return {"ERR RANGE"};
    }
    const int minimum = static_cast<int>(min_priority);
    const int limit = static_cast<int>(limit_value);
    const vector<Note> matches =
        search::filter_notes(registry.all_notes(), args[0], minimum);
    vector<Note> ordered = search::sort_notes(matches, args[2]);
    if (static_cast<int>(ordered.size()) > limit) {
        ordered.resize(static_cast<size_t>(limit));
    }
    if (ordered.empty()) return {"NONE"};
    vector<string> lines;
    for (const Note &note : ordered) lines.push_back(metrics::render_list_note(note));
    lines.push_back("COUNT n=" + to_string(ordered.size()));
    return lines;
}

vector<string> handle_report(Registry &registry, const vector<string> &args) {
    i64 limit_value = 0;
    if (!lexer::decode_int(args[1], limit_value)) return {BAD_ERR};
    if (!valid_notebook(args[0])) return {BAD_ERR};
    if (limit_value < 1 || limit_value > 100) return {"ERR RANGE"};
    const int limit = static_cast<int>(limit_value);
    const vector<Note> matches = search::filter_notes(registry.all_notes(), args[0], 0);
    const vector<Note> shown = search::rank_notes(matches, limit);
    return metrics::build_report(matches, shown);
}

vector<string> dispatch(OperationEngine &engine, const string &command,
                        const vector<string> &args) {
    Registry &registry = engine.registry();
    if (command == "ADD") return engine.add(args).lines;
    if (command == "EDIT") return engine.edit(args).lines;
    if (command == "DELETE") return engine.remove(args).lines;
    if (command == "UNDO") return engine.undo(args).lines;
    if (command == "SHOW") {
        i64 id = 0;
        if (!lexer::decode_int(args[0], id)) return {BAD_ERR};
        const Note *note = registry.get(id);
        if (note == nullptr) return {"ERR NOT_FOUND"};
        return {metrics::render_note(*note)};
    }
    if (command == "FIND") return handle_find(registry, args);
    if (command == "REPORT") return handle_report(registry, args);
    return {BAD_ERR};
}

vector<string> run(istream &input) {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    vector<string> output;
    string line;
    while (getline(input, line)) {
        vector<string> tokens;
        string error;
        if (!lexer::tokenize(line, tokens, error)) {
            output.push_back(BAD_ERR);
            continue;
        }
        if (tokens.empty()) continue;
        if (lexer::is_stop_word(tokens[0])) {
            if (tokens.size() != 1) {
                output.push_back(BAD_ERR);
                continue;
            }
            break;
        }
        Parsed parsed;
        bool blank = false;
        if (!lexer::parse_command(line, parsed, blank, error)) {
            if (!blank) output.push_back(BAD_ERR);
            continue;
        }
        const vector<string> lines = dispatch(engine, parsed.command, parsed.args);
        output.insert(output.end(), lines.begin(), lines.end());
    }
    return output;
}
}  // namespace

int main() {
    const vector<string> output = run(cin);
    for (const string &line : output) cout << line << '\n';
    return 0;
}
