#include "common.hpp"

using namespace std;

namespace engine {

namespace {

string status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "ERR SYNTAX";
        case Status::BadArg: return "ERR ARG";
        case Status::Range: return "ERR RANGE";
        case Status::NotFound: return "ERR NOT_FOUND";
        case Status::Duplicate: return "ERR DUPLICATE";
        case Status::Empty: return "ERR EMPTY";
        case Status::NoScan: return "ERR NO_SCAN";
        default: return "ERR SYNTAX";
    }
}

vector<string> handle_line(OperationEngine &engine, const string &raw, bool &stop) {
    const vector<string> words = tokenize(raw);
    if (words.empty()) return {};
    const string &verb = words[0];
    if (verb == "EXIT" || verb == "QUIT") {
        stop = true;
        return {};
    }
    const vector<string> args(words.begin() + 1, words.end());
    try {
        if (verb == "REGISTER") return engine.handle_register(args);
        if (verb == "UPDATE") return engine.handle_update(args);
        if (verb == "REMOVE") return engine.handle_remove(args);
        if (verb == "SCAN") return engine.handle_scan(args);
        if (verb == "FILTER") return engine.handle_filter(args);
        if (verb == "REPORT") return engine.handle_report(args);
        if (verb == "ROLLBACK") return engine.handle_rollback(args);
        if (verb == "METRICS") return engine.handle_metrics(args);
        return {"ERR SYNTAX"};
    } catch (const Fault &fault) {
        return {status_code(fault.status)};
    }
}

}  // namespace

}  // namespace engine

int main() {
    using namespace engine;
    ios::sync_with_stdio(false);
    Repository repo;
    JournalLog journal;
    OperationEngine engine(repo, journal);
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        bool stop = false;
        const vector<string> lines = handle_line(engine, line, stop);
        for (const string &out : lines) cout << out << '\n';
        if (stop) break;
    }
    return 0;
}
