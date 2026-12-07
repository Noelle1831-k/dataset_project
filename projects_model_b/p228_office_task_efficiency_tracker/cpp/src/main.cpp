#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string trimLine(const string& raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && (raw[begin] == ' ' || raw[begin] == '\t'
                           || raw[begin] == '\r' || raw[begin] == '\n')) {
        begin += 1;
    }
    while (end > begin && (raw[end - 1] == ' ' || raw[end - 1] == '\t'
                           || raw[end - 1] == '\r' || raw[end - 1] == '\n')) {
        end -= 1;
    }
    return raw.substr(begin, end - begin);
}

class Router {
public:
    bool handle(const string& line, ostream& out) {
        Command cmd;
        try {
            cmd = tokenizeLine(line);
        } catch (const ParseError& error) {
            out << "ERR " << statusCode(error.code) << "\n";
            return true;
        }
        if (cmd.name == "EXIT" || cmd.name == "QUIT") {
            return false;
        }
        Outcome result;
        try {
            if (cmd.name == "ADD") {
                result = engine_.applyAdd(cmd);
            } else if (cmd.name == "LOG") {
                result = engine_.applyLog(cmd);
            } else if (cmd.name == "DONE") {
                result = engine_.applyDone(cmd);
            } else if (cmd.name == "REMOVE") {
                result = engine_.applyRemove(cmd);
            } else if (cmd.name == "ROLLBACK") {
                result = engine_.applyRollback(cmd);
            } else if (cmd.name == "FILTER") {
                result = runFilter(registry_, cmd);
            } else if (cmd.name == "REPORT") {
                result = runReport(registry_, cmd);
            } else {
                out << "ERR UNKNOWN\n";
                return true;
            }
        } catch (const ParseError& error) {
            out << "ERR " << statusCode(error.code) << "\n";
            return true;
        }
        for (size_t index = 0; index < result.lines.size(); ++index) {
            out << result.lines[index] << "\n";
        }
        return true;
    }

private:
    JournalLog journal_;
    Registry registry_;
    OperationEngine engine_{registry_, journal_};
};

}  // namespace

int engine::runStream(istream& in, ostream& out) {
    Router router;
    string raw;
    while (getline(in, raw)) {
        string line = trimLine(raw);
        if (line.empty()) {
            continue;
        }
        if (!router.handle(line, out)) {
            break;
        }
    }
    out.flush();
    return 0;
}

int main(void) {
    ios::sync_with_stdio(false);
    return engine::runStream(cin, cout);
}
