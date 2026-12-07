#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
vector<string> initCommand(const Args &args, Registry &registry, JournalLog &journal) {
    const vector<string> allowed = {"max"};
    if (rejectExtra(args, allowed)) {
        return {"ERR ARG"};
    }
    int maximum = 8;
    if (args.count("max") != 0) {
        if (!parseInteger(args.at("max"), 1, 32, maximum)) {
            return {"ERR ARG"};
        }
    }
    registry.reset(maximum);
    journal.clear();
    ostringstream out;
    out << "OK INIT max=" << maximum << " count=0";
    return {out.str()};
}

struct LineResult {
    vector<string> lines;
    bool stop = false;
};

LineResult handleLine(const string &line, Registry &registry, JournalLog &journal,
                      bool &ready) {
    const ParsedLine parsed = tokenize(line);
    if (parsed.error == "BLANK") {
        return {};
    }
    if (!parsed.error.empty()) {
        return {{"ERR SYNTAX"}, false};
    }
    if (parsed.command == "EXIT" || parsed.command == "QUIT") {
        if (!parsed.args.empty()) {
            return {{"ERR ARG"}, false};
        }
        return {{}, true};
    }
    if (parsed.command == "INIT") {
        vector<string> lines = initCommand(parsed.args, registry, journal);
        if (!lines.empty() && lines[0].rfind("OK ", 0) == 0) {
            ready = true;
        }
        return {lines, false};
    }
    if (!ready) {
        return {{"ERR STATE"}, false};
    }
    if (parsed.command == "REGISTER") {
        return {registerRacer(registry, journal, parsed.args), false};
    }
    if (parsed.command == "TUNE") {
        return {tuneRacer(registry, journal, parsed.args), false};
    }
    if (parsed.command == "RUN") {
        return {runRace(registry, journal, parsed.args), false};
    }
    if (parsed.command == "UNDO") {
        return {undoLast(registry, journal, parsed.args), false};
    }
    if (parsed.command == "STANDINGS") {
        return {standings(registry, parsed.args), false};
    }
    if (parsed.command == "STATS") {
        return {statistics(registry, parsed.args), false};
    }
    return {{"ERR UNKNOWN"}, false};
}
}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    bool ready = false;
    string line;
    while (getline(cin, line)) {
        LineResult result = handleLine(line, registry, journal, ready);
        for (const string &text : result.lines) {
            cout << text << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
