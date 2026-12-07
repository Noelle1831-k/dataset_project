#include "common.hpp"
using namespace std;
using namespace engine;

bool dispatch(OperationEngine &engine, const vector<string> &tokens) {
    const string &command = tokens.front();
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) fail("arg");
        return true;
    }
    vector<string> lines;
    if (command == "REGISTER") lines = engine.add(split_fields({tokens.begin() + 1, tokens.end()}));
    else if (command == "UPDATE") lines = engine.update(split_fields({tokens.begin() + 1, tokens.end()}));
    else if (command == "REMOVE") lines = engine.remove(split_fields({tokens.begin() + 1, tokens.end()}));
    else if (command == "ROLLBACK") lines = engine.rollback(split_fields({tokens.begin() + 1, tokens.end()}));
    else if (command == "FILTER") {
        for (const Threat &threat : filter_rows(engine.registry, {tokens.begin() + 1, tokens.end()})) lines.push_back(render_threat(threat));
        lines.push_back("COUNT " + to_string(lines.size()));
    } else if (command == "LEADERBOARD") {
        const Board board = leaderboard(engine.registry, split_fields({tokens.begin() + 1, tokens.end()}));
        for (size_t index = 0; index < board.rows.size(); ++index) {
            lines.push_back(render_rank(index + 1, board.rows[index], rank_value(board.rows[index], board.metric)));
        }
        lines.push_back("TOTAL " + to_string(board.rows.size()));
    } else if (command == "REPORT") {
        if (tokens.size() != 1) fail("arg");
        lines.push_back(render_report(engine.registry, engine.journal));
    } else {
        fail("syntax");
    }
    for (const string &line : lines) cout << line << '\n';
    return false;
}

int engine::run(istream &input) {
    OperationEngine engine;
    string line;
    while (getline(input, line)) {
        const vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        try {
            if (dispatch(engine, tokens)) break;
        } catch (const ProtocolError &error) {
            string code = error.what();
            transform(code.begin(), code.end(), code.begin(), [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
            cout << "ERR " << code << '\n';
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}

int main() { return engine::run(cin); }
