#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string trimLine(const string &line) {
    size_t start = 0;
    size_t end = line.size();
    while (start < end && std::isspace(static_cast<unsigned char>(line[start])) != 0) {
        start += 1;
    }
    while (end > start && std::isspace(static_cast<unsigned char>(line[end - 1])) != 0) {
        end -= 1;
    }
    return line.substr(start, end - start);
}

vector<string> route(Registry &reg, Journal &journal, i64 &seq, const Parsed &parsed) {
    static const vector<string> rankAllowed = {"k", "type", "minposture", "maxrisk"};
    static const vector<string> noFields;
    string err;

    if (parsed.command == "ENROLL") {
        return opEnroll(reg, journal, seq, parsed.fields);
    }
    if (parsed.command == "UPDATE") {
        return opUpdate(reg, journal, seq, parsed.fields);
    }
    if (parsed.command == "THREAT") {
        return opThreat(reg, journal, seq, parsed.fields);
    }
    if (parsed.command == "SCAN") {
        return opScan(reg, parsed.fields);
    }
    if (parsed.command == "RANK") {
        if (!checkShape(parsed.fields, rankAllowed, noFields, err)) {
            return vector<string>{"ERR " + err};
        }
        RankQuery query;
        if (!parseRankBounds(parsed.fields, query, err)) {
            return vector<string>{"ERR " + err};
        }
        vector<Device> rows;
        i64 total = 0;
        searchRank(registryOrdered(reg), query, rows, total);
        return renderRank(rows, total);
    }
    if (parsed.command == "ROLLBACK") {
        return opRollback(reg, journal, seq, parsed.fields);
    }
    if (parsed.command == "REPORT") {
        if (!checkShape(parsed.fields, noFields, noFields, err)) {
            return vector<string>{"ERR " + err};
        }
        MetricsReport report = evaluateMetrics(registryOrdered(reg));
        return renderReport(report);
    }
    return vector<string>{"ERR SYNTAX"};
}

}  // namespace

int main() {
    Registry reg;
    Journal journal;
    i64 seq = 0;
    string line;
    while (std::getline(cin, line)) {
        string trimmed = trimLine(line);
        if (trimmed.empty()) {
            continue;
        }
        Parsed parsed;
        if (!tokenize(trimmed, parsed)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (!parsed.fields.values.empty()) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        vector<string> out = route(reg, journal, seq, parsed);
        for (const string &row : out) {
            cout << row << "\n";
        }
    }
    return 0;
}
