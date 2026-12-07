#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
    Registry reg;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        Parsed parsed;
        try {
            parsed = parseLine(line);
        } catch (const BadArg &) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (parsed.verb.empty()) continue;
        if (parsed.verb == "EXIT" || parsed.verb == "QUIT") break;
        try {
            vector<string> lines;
            if (parsed.verb == "REGISTER" || parsed.verb == "UPDATE" || parsed.verb == "DEFEAT") {
                journal.record(reg);
                try {
                    lines = parsed.verb == "REGISTER" ? opRegister(reg, parsed)
                          : parsed.verb == "UPDATE" ? opUpdate(reg, parsed)
                                                    : opDefeat(reg, parsed);
                } catch (...) {
                    journal.dropLast();
                    throw;
                }
                if (!lines.empty() && lines[0].compare(0, 2, "OK") != 0) journal.dropLast();
            } else if (parsed.verb == "INSPECT") {
                exactShape(parsed, {"id"});
                i64 id = decodeInt(parsed.get("id"));
                Monster *monster = reg.find(id);
                lines = monster == nullptr ? vector<string>{"ERR NOT_FOUND id=" + to_string(id)}
                                           : vector<string>{monsterLine(*monster)};
            } else if (parsed.verb == "FILTER") {
                lines = filterRecords(reg, parsed);
            } else if (parsed.verb == "ROLLBACK") {
                exactShape(parsed, {"n"});
                lines = {journal.rollback(reg, decodeInt(parsed.get("n")))};
            } else if (parsed.verb == "REPORT") {
                exactShape(parsed, {});
                lines = {reportLine(reg)};
            } else {
                lines = {"ERR UNKNOWN verb=" + parsed.verb};
            }
            for (const auto &output : lines) cout << output << '\n';
        } catch (const BadArg &) {
            cout << "ERR SYNTAX\n";
        } catch (...) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
