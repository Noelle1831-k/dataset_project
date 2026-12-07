#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> handleCommand(OperationEngine &engine, const string &verb,
                                    const map<string, string> &pairs) {
    if (verb == "REGISTER") {
        return {engine.registerSegment(pairs)};
    }
    if (verb == "UPDATE") {
        return {engine.updateSegment(pairs)};
    }
    if (verb == "REMOVE") {
        return {engine.removeSegment(pairs)};
    }
    if (verb == "INSPECT") {
        return {engine.inspectSegment(pairs)};
    }
    if (verb == "ROLLBACK") {
        return {engine.rollback(pairs)};
    }
    if (verb == "FILTER") {
        vector<Segment> rows;
        i64 total = applyFilter(engine.repo(), pairs, rows);
        vector<string> lines;
        lines.push_back("MATCH n=" + to_string(total));
        for (const auto &seg : rows) {
            lines.push_back(renderSegment(seg));
        }
        return lines;
    }
    if (verb == "ROUTE") {
        string src = decodeName(pairs, "from", true);
        string dst = decodeName(pairs, "to", true);
        vector<string> prefs = {"FASTEST", "SAFEST", "BALANCED"};
        string pref = decodeEnum(pairs, "pref", prefs, false, "FASTEST");
        i64 cost = 0;
        i64 hops = 0;
        vector<string> path;
        if (!findRoute(engine.repo(), src, dst, pref, cost, hops, path)) {
            fail(Status::NoRoute);
        }
        string joined;
        for (size_t i = 0; i < path.size(); ++i) {
            if (i > 0) {
                joined += ">";
            }
            joined += path[i];
        }
        ostringstream out;
        out << "ROUTE cost=" << cost << " hops=" << hops << " path=" << joined;
        return {out.str()};
    }
    if (verb == "REPORT") {
        if (!pairs.empty()) {
            fail(Status::BadArg);
        }
        vector<string> lines;
        buildReport(engine.repo(), lines);
        return lines;
    }
    fail(Status::Syntax);
    return {};
}

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        bool blank = true;
        for (size_t i = 0; i < line.size(); ++i) {
            char ch = line[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                blank = false;
                break;
            }
        }
        if (blank) {
            continue;
        }
        string verb;
        map<string, string> pairs;
        if (!parseLine(line, verb, pairs)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (verb == "EXIT" || verb == "QUIT") {
            if (!pairs.empty()) {
                cout << "ERR ARG\n";
                continue;
            }
            break;
        }
        try {
            vector<string> lines = handleCommand(engine, verb, pairs);
            for (const auto &item : lines) {
                cout << item << "\n";
            }
        } catch (const Failure &failure) {
            cout << statusText(failure.status) << "\n";
        }
    }
    return 0;
}
