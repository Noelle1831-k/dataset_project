#include "common.hpp"

using namespace std;

namespace engine {

namespace {

struct Outcome {
    vector<string> lines;
    bool stop = false;
};

Outcome dispatch(Registry &reg, Journal &log, const vector<string> &tokens) {
    const string command = tokens[0];
    const vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            throw ProtocolError("ERR SYNTAX");
        }
        return Outcome{{}, true};
    }
    if (command == "REGISTER") {
        return Outcome{op_register(reg, log, args), false};
    }
    if (command == "UPDATE") {
        return Outcome{op_update(reg, log, args), false};
    }
    if (command == "REMOVE") {
        return Outcome{op_remove(reg, log, args), false};
    }
    if (command == "ROLLBACK") {
        return Outcome{op_rollback(reg, log, args), false};
    }
    if (command == "FILTER") {
        return Outcome{render_filter(reg, args), false};
    }
    if (command == "LEADERBOARD") {
        return Outcome{render_leaderboard(reg, args), false};
    }
    if (command == "REPORT") {
        if (!args.empty()) {
            throw ProtocolError("ERR SYNTAX");
        }
        return Outcome{render_report(reg), false};
    }
    throw ProtocolError("ERR SYNTAX");
}

}  // namespace

int run(istream &in, ostream &out) {
    Registry reg;
    Journal log;
    string line;
    bool stopped = false;
    while (getline(in, line)) {
        if (stopped) {
            break;
        }
        const vector<string> tokens = split_words(line);
        if (tokens.empty()) {
            continue;
        }
        try {
            if (tokens.size() > kMaxTokens) {
                throw ProtocolError("ERR SYNTAX");
            }
            const Outcome result = dispatch(reg, log, tokens);
            for (const string &text : result.lines) {
                out << text << '\n';
            }
            if (result.stop) {
                stopped = true;
            }
        } catch (const ProtocolError &err) {
            out << err.code() << '\n';
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run(std::cin, std::cout);
}
