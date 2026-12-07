#include "app.hpp"

using namespace std;

bool dispatch(Engine &engine, const vector<string> &tokens,
              vector<string> &out) {
    const string &command = tokens[0];
    if (command == "EVENT") {
        cmd_event(engine, tokens, out);
    } else if (command == "RULE") {
        cmd_rule(engine, tokens, out);
    } else if (command == "SCAN") {
        cmd_scan(engine, tokens, out);
    } else if (command == "ACK") {
        cmd_ack(engine, tokens, out);
    } else if (command == "LIST") {
        cmd_list(engine, tokens, out);
    } else if (command == "RANK") {
        cmd_rank(engine, tokens, out);
    } else if (command == "STATS") {
        cmd_stats(engine, tokens, out);
    } else if (command == "UNDO") {
        if (tokens.size() != 1) {
            out.push_back("ERR SYNTAX");
            return false;
        }
        string action = undo_last(engine);
        if (action.empty()) {
            out.push_back("ERR EMPTY");
        } else {
            out.push_back("OK UNDO " + action);
        }
    } else if (command == "QUIT") {
        if (tokens.size() != 1) {
            out.push_back("ERR SYNTAX");
            return false;
        }
        return true;
    } else {
        out.push_back("ERR UNKNOWN");
    }
    return false;
}

int run_stream(istream &input, ostream &output) {
    Engine engine;
    engine.init();
    string line;
    while (getline(input, line)) {
        vector<string> tokens = tokenize_line(line);
        if (tokens.empty()) {
            continue;
        }
        vector<string> lines;
        bool stop = dispatch(engine, tokens, lines);
        for (const string &text : lines) {
            output << text << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    return run_stream(cin, cout);
}
