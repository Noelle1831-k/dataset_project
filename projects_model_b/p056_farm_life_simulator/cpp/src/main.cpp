#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::route(Engine &eng, const string &command, const map<string, string> &pairs) {
    if (command == "INIT") {
        return ops_init(eng, pairs);
    }
    if (!eng.active) {
        throw Fault{"ERR NO_INIT"};
    }
    if (command == "PLANT") {
        return ops_plant(eng, pairs);
    }
    if (command == "RAISE") {
        return ops_raise(eng, pairs);
    }
    if (command == "TEND") {
        return ops_tend(eng, pairs);
    }
    if (command == "ADVANCE") {
        return ops_advance(eng, pairs);
    }
    if (command == "SELL") {
        return ops_sell(eng, pairs);
    }
    if (command == "FILTER") {
        return srch_filter(*eng.reg, pairs);
    }
    if (command == "REPORT") {
        return met_report(*eng.reg);
    }
    if (command == "ROLLBACK") {
        i64 steps = lex_int(pairs, "steps", 1, 64);
        int depth = jrn_rollback(*eng.log, *eng.reg, steps);
        if (depth == 0) {
            throw Fault{"ERR ROLLBACK_RANGE"};
        }
        return {"OK ROLLBACK steps=" + to_string(steps) + " depth=" + to_string(depth) +
                " tick=" + to_string(eng.reg->tick) + " cash=" + to_string(eng.reg->cash)};
    }
    throw Fault{"ERR UNKNOWN_COMMAND"};
}

int engine::runSession(std::istream &in, std::ostream &out) {
    Registry registry;
    Journal log;
    Engine eng;
    eng.reg = &registry;
    eng.log = &log;
    string line;
    while (std::getline(in, line)) {
        try {
            string command;
            vector<string> tokens;
            if (!lex_split(line, command, tokens)) {
                continue;
            }
            if (command == "EXIT" || command == "QUIT") {
                return 0;
            }
            map<string, string> pairs;
            lex_pairs(tokens, pairs);
            vector<string> lines = route(eng, command, pairs);
            for (const string &item : lines) {
                out << item << "\n";
            }
        } catch (const Fault &fault) {
            out << fault.code << "\n";
        } catch (...) {
            out << "ERR BAD_TYPE\n";
        }
    }
    return 0;
}

int main() {
    return runSession(std::cin, std::cout);
}
