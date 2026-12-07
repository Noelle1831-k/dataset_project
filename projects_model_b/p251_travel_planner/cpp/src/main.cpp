#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool blank_line(const std::string &line) {
    return line.find_first_not_of(" \t\r\n") == std::string::npos;
}

void emit_error(const Fault &fault) {
    cout << "ERR " << fault.code << "\n";
}

Lines dispatch(Engine &engine, const std::string &head, const Fields &fields) {
    if (head == "ROUTE") {
        return apply_create(engine, fields);
    }
    if (head == "UPDATE") {
        return apply_update(engine, fields);
    }
    if (head == "REMOVE") {
        return apply_remove(engine, fields);
    }
    if (head == "ROLLBACK") {
        return apply_rollback(engine, fields);
    }
    if (head == "PLAN") {
        return apply_plan(engine, fields);
    }
    if (head == "FILTER") {
        return apply_filter(engine, fields);
    }
    if (head == "LEADERBOARD") {
        return apply_leaderboard(engine, fields);
    }
    if (head == "REPORT") {
        return apply_report(engine, fields);
    }
    fail("SYNTAX");
}

}  // namespace

int main(void) {
    ios::sync_with_stdio(false);
    Engine engine;
    std::string line;
    while (std::getline(cin, line)) {
        while (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (blank_line(line)) {
            continue;
        }
        Lines lines;
        bool stop = false;
        try {
            Lines tokens = tokenize(line);
            const std::string &head = tokens.front();
            if (head == "EXIT" || head == "QUIT" || head == "EOF") {
                stop = true;
            } else {
                Fields fields = decode_kv(Lines(tokens.begin() + 1, tokens.end()));
                lines = dispatch(engine, head, fields);
            }
        } catch (const Fault &fault) {
            emit_error(fault);
            continue;
        } catch (...) {
            cout << "ERR ARG\n";
            continue;
        }
        if (stop) {
            break;
        }
        for (const std::string &row : lines) {
            cout << row << "\n";
        }
    }
    return 0;
}
