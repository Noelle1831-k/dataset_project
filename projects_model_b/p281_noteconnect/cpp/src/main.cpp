#include "common.hpp"

using namespace std;
using namespace engine;

string engine::code_for(Status status) {
    switch (status) {
    case Status::Syntax:
        return "SYNTAX";
    case Status::BadArg:
        return "BAD_ARG";
    case Status::NotFound:
        return "NOT_FOUND";
    case Status::Exists:
        return "EXISTS";
    case Status::Range:
        return "RANGE";
    case Status::Unknown:
        return "UNKNOWN";
    case Status::Empty:
        return "EMPTY";
    case Status::Ok:
    default:
        return "OK";
    }
}

namespace {

bool valid_id(const string& token) {
    return valid_name(token, 16);
}

Outcome handle(OperationEngine& engine, const Tokens& tokens) {
    string command = command_name(tokens);
    if (command == "ADD") {
        if (!arity_is(tokens, 5)) {
            return failure(Status::Syntax);
        }
        if (!valid_id(tokens.items[1]) || !valid_name(tokens.items[2]) ||
            !valid_name(tokens.items[3])) {
            return failure(Status::BadArg);
        }
        i64 score = 0;
        if (parse_uint(tokens.items[4], kMinScore, kMaxScore, score) != Status::Ok) {
            return failure(Status::BadArg);
        }
        return engine.add(tokens.items[1], tokens.items[2], tokens.items[3], score);
    }
    if (command == "LINK") {
        if (!arity_is(tokens, 3)) {
            return failure(Status::Syntax);
        }
        if (!valid_id(tokens.items[1]) || !valid_id(tokens.items[2])) {
            return failure(Status::BadArg);
        }
        return engine.link(tokens.items[1], tokens.items[2]);
    }
    if (command == "UPDATE") {
        if (!arity_is(tokens, 4)) {
            return failure(Status::Syntax);
        }
        if (!valid_id(tokens.items[1]) || !valid_name(tokens.items[2])) {
            return failure(Status::BadArg);
        }
        i64 score = 0;
        if (parse_uint(tokens.items[3], kMinScore, kMaxScore, score) != Status::Ok) {
            return failure(Status::BadArg);
        }
        return engine.update(tokens.items[1], tokens.items[2], score);
    }
    if (command == "REMOVE") {
        if (!arity_is(tokens, 2)) {
            return failure(Status::Syntax);
        }
        if (!valid_id(tokens.items[1])) {
            return failure(Status::BadArg);
        }
        return engine.remove(tokens.items[1]);
    }
    if (command == "ROLLBACK") {
        if (!arity_is(tokens, 2)) {
            return failure(Status::Syntax);
        }
        i64 steps = 0;
        if (parse_uint(tokens.items[1], 1, 10000, steps) != Status::Ok) {
            return failure(Status::BadArg);
        }
        return engine.rollback(static_cast<size_t>(steps));
    }
    if (command == "CONNECT") {
        if (!arity_is(tokens, 3)) {
            return failure(Status::Syntax);
        }
        if (!valid_id(tokens.items[1])) {
            return failure(Status::BadArg);
        }
        i64 depth = 0;
        if (parse_uint(tokens.items[2], 0, kMaxDepth, depth) != Status::Ok) {
            return failure(Status::BadArg);
        }
        if (!engine.registry.has(tokens.items[1])) {
            return failure(Status::NotFound);
        }
        Traversal result = traverse(engine.registry, tokens.items[1], depth);
        vector<string> lines{"OK CONNECT " + tokens.items[1],
                             "NETWORK nodes=" + to_string(result.nodes) +
                                 " edges=" + to_string(result.edges)};
        for (const auto& level : result.levels) {
            string joined;
            for (const string& id : level.second) {
                if (!joined.empty()) {
                    joined += " ";
                }
                joined += id;
            }
            lines.push_back("LEVEL " + to_string(level.first) + " " + joined);
        }
        return success(lines);
    }
    if (command == "REPORT") {
        if (!arity_is(tokens, 4)) {
            return failure(Status::Syntax);
        }
        if (!valid_name(tokens.items[1])) {
            return failure(Status::BadArg);
        }
        i64 minimum = 0;
        i64 limit = 0;
        if (parse_uint(tokens.items[2], kMinScore, kMaxScore, minimum) != Status::Ok ||
            parse_uint(tokens.items[3], 1, kMaxTop, limit) != Status::Ok) {
            return failure(Status::BadArg);
        }
        vector<Note> selected = filter_notes(engine.registry, tokens.items[1], minimum);
        vector<string> lines{"OK REPORT count=" + to_string(selected.size())};
        vector<string> rendered = render_report(selected, static_cast<size_t>(limit));
        lines.insert(lines.end(), rendered.begin(), rendered.end());
        return success(lines);
    }
    return failure(Status::Unknown);
}

} // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (std::getline(std::cin, line)) {
        line = trim_copy(line);
        if (line.empty()) {
            continue;
        }
        Tokens tokens = lex_line(line);
        if (!tokens.ok()) {
            std::cout << "ERR " << code_for(tokens.status) << "\n";
            continue;
        }
        if (command_name(tokens) == "EXIT" || command_name(tokens) == "QUIT") {
            break;
        }
        Outcome result = handle(engine, tokens);
        if (!result.ok()) {
            std::cout << "ERR " << code_for(result.status) << "\n";
        } else {
            for (const string& output : result.lines) {
                std::cout << output << "\n";
            }
        }
    }
    return 0;
}
