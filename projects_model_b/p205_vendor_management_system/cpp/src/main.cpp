#include <exception>

#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool isKnownVerb(const string &cmd) {
    return cmd == "REGISTER" || cmd == "UPDATE" || cmd == "REMOVE" || cmd == "RATE"
        || cmd == "ROLLBACK" || cmd == "FILTER" || cmd == "REPORT";
}

vector<string> route(const string &cmd, Repository &reg, JournalLog &jrn, const Token &tok) {
    if (cmd == "REGISTER") {
        return opRegister(reg, jrn, tok);
    }
    if (cmd == "UPDATE") {
        return opUpdate(reg, jrn, tok);
    }
    if (cmd == "REMOVE") {
        return opRemove(reg, jrn, tok);
    }
    if (cmd == "RATE") {
        return opRate(reg, jrn, tok);
    }
    if (cmd == "ROLLBACK") {
        return opRollback(reg, jrn, tok);
    }
    if (cmd == "FILTER") {
        return handleFilter(reg, jrn, tok);
    }
    return handleReport(reg, jrn, tok);
}

}  // namespace

int main() {
    Repository reg;
    JournalLog jrn;
    string line;
    while (getline(cin, line)) {
        const string text = trimLine(line);
        if (text.empty()) {
            continue;
        }
        const Token tok = tokenize(text);
        if (tok.cmd == "EXIT" || tok.cmd == "QUIT") {
            break;
        }
        vector<string> out;
        if (!isKnownVerb(tok.cmd)) {
            out = fail("SYNTAX", "unknown command " + tok.cmd);
        } else if (tok.duplicateKey) {
            out = fail("SYNTAX", "duplicate field");
        } else {
            try {
                out = route(tok.cmd, reg, jrn, tok);
            } catch (const std::exception &) {
                out = fail("INTERNAL", "engine failure");
            } catch (...) {
                out = fail("INTERNAL", "engine failure");
            }
        }
        for (size_t index = 0; index < out.size(); ++index) {
            cout << out[index] << "\n";
        }
    }
    return 0;
}
