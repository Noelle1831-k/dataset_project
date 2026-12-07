#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
vector<string> route_query(OperationEngine& engine, const Args& args) {
    const string mode = args.count("mode") ? args.at("mode") : "filter";
    if (mode == "filter") return query_filter(engine.repo, args);
    if (mode == "top") return query_top(engine.repo, args);
    if (mode == "stats") return query_stats(engine.repo, args);
    throw Fault{Status::BadArg};
}

bool dispatch(OperationEngine& engine, const Parsed& parsed) {
    vector<string> lines;
    if (parsed.stop) return true;
    if (parsed.command == "CREATE") lines = engine.create(parsed.args);
    else if (parsed.command == "NOTE") lines = engine.note(parsed.args);
    else if (parsed.command == "UPDATE") lines = engine.update(parsed.args);
    else if (parsed.command == "REMOVE") lines = engine.remove(parsed.args);
    else if (parsed.command == "ROLLBACK") lines = engine.rollback(parsed.args);
    else if (parsed.command == "QUERY") lines = route_query(engine, parsed.args);
    else throw Fault{Status::Syntax};
    for (const string& line : lines) cout << line << '\n';
    return false;
}
}  // namespace

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        try {
            const Parsed parsed = tokenize(line);
            if (dispatch(engine, parsed)) break;
        } catch (const Fault& fault) {
            cout << "ERR " << code_name(fault.status) << '\n';
        } catch (...) {
            cout << "ERR INTERNAL" << '\n';
        }
    }
    return 0;
}
