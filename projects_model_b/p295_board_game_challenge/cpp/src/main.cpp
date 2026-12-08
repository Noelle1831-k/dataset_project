#include "common.hpp"
#include <iostream>
using namespace engine;
using namespace std;

string engine::status_code(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::State: return "STATE";
        case Status::Energy: return "ENERGY";
        case Status::Limit: return "LIMIT";
    }
    return "BAD_ARG";
}

static vector<string> dispatch(const string &command, const vector<string> &tokens,
                               OperationEngine &engine) {
    unordered_map<string, string> fields;
    Challenge *challenge = nullptr;
    if (command == "INIT") {
        if (!decode_fields(tokens, INIT_KEYS, fields)) return {"ERR BAD_ARG"};
        const Status status = engine.init(fields, challenge);
        if (status != Status::Ok) return {"ERR " + status_code(status)};
        return {"OK INIT " + challenge->cid};
    }
    if (command == "MOVE") {
        if (!decode_fields(tokens, {"id", "points", "cost"}, fields)) return {"ERR BAD_ARG"};
        const Status status = engine.move(fields, challenge);
        if (status != Status::Ok) return {"ERR " + status_code(status)};
        return {"OK MOVE " + challenge->cid + " status=" + challenge->status +
                " score=" + to_string(challenge->score) + " energy=" + to_string(challenge->energy) +
                " moves=" + to_string(challenge->moves)};
    }
    if (command == "UNDO") {
        if (!decode_fields(tokens, {"id"}, fields)) return {"ERR BAD_ARG"};
        const Status status = engine.undo(fields, challenge);
        if (status != Status::Ok) return {"ERR " + status_code(status)};
        return {"OK UNDO " + challenge->cid + " status=" + challenge->status +
                " score=" + to_string(challenge->score) + " energy=" + to_string(challenge->energy) +
                " moves=" + to_string(challenge->moves)};
    }
    if (command == "SCORE") {
        if (!decode_fields(tokens, {"id"}, fields) || fields.find("id") == fields.end()) {
            return {"ERR BAD_ARG"};
        }
        const Challenge *found = engine.registry().get(fields.at("id"));
        if (found == nullptr) return {"ERR NOT_FOUND"};
        return {score_line(*found)};
    }
    if (command == "QUERY") {
        if (!decode_fields(tokens, QUERY_KEYS, fields)) return {"ERR BAD_ARG"};
        Criteria criteria;
        if (!build_criteria(fields, criteria)) return {"ERR BAD_ARG"};
        return query_lines(run_query(engine.registry().all(), criteria));
    }
    if (command == "STATS") {
        if (!tokens.empty()) return {"ERR BAD_ARG"};
        return {stats_line(engine.registry())};
    }
    return {"ERR UNKNOWN"};
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        const vector<string> tokens = tokenize(raw);
        if (tokens.empty()) continue;
        const string command = uppercase(tokens[0]);
        if (command == "EXIT" || command == "QUIT") {
            if (tokens.size() > 1) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            break;
        }
        const vector<string> input(tokens.begin() + 1, tokens.end());
        for (const string &line : dispatch(command, input, engine)) cout << line << '\n';
    }
    return 0;
}
