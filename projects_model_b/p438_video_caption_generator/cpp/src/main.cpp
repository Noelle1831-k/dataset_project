#include "common.hpp"
using namespace std;
using namespace engine;

static void emit_result(const OpResult& result) {
    if (!result.ok) {
        cout << error_line(result.error) << '\n';
    } else if (result.data != nullptr) {
        cout << report_line(*result.data) << '\n';
    } else {
        cout << result.line << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    VideoRegistry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        const ParsedLine parsed = parse_pairs(line);
        if (parsed.cmd.empty()) continue;
        if (parsed.cmd == "EXIT" || parsed.cmd == "QUIT") break;
        if (!parsed.error.empty()) {
            cout << error_line(parsed.error) << '\n';
            continue;
        }
        if (parsed.cmd == "REGISTER") {
            emit_result(engine.reg(parsed.pairs));
        } else if (parsed.cmd == "CAPTION") {
            emit_result(engine.caption(parsed.pairs));
        } else if (parsed.cmd == "REVISE") {
            emit_result(engine.revise(parsed.pairs));
        } else if (parsed.cmd == "REMOVE") {
            emit_result(engine.remove(parsed.pairs));
        } else if (parsed.cmd == "REPORT") {
            emit_result(engine.report(parsed.pairs));
        } else if (parsed.cmd == "ROLLBACK") {
            emit_result(engine.rollback(parsed.pairs));
        } else if (parsed.cmd == "LEADERBOARD") {
            const Leaderboard board = decode_leaderboard(parsed.pairs, registry);
            if (!board.ok) {
                cout << error_line(board.error) << '\n';
            } else {
                for (const string& text : leaderboard_lines(board.selected)) {
                    cout << text << '\n';
                }
            }
        } else {
            cout << error_line("CMD") << '\n';
        }
    }
    return 0;
}
