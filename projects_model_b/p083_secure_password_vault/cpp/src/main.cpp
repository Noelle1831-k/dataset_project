#include "common.hpp"
#include <iostream>
using namespace std;
using namespace engine;

static bool handleFilter(const map<string, string>& args, Registry& registry,
                         vector<string>& lines, string& err) {
    if (!ensureKeys(args, {}, {"vault", "min_strength", "grade", "sort", "limit"}, err)) {
        return false;
    }
    string vault = args.count("vault") ? args.at("vault") : "";
    if (!vault.empty() && !validVault(vault)) { err = "ARG"; return false; }
    i64 minimum = 0;
    if (args.count("min_strength")
        && !parseBounded(args.at("min_strength"), 0, 10000, minimum)) {
        err = "ARG"; return false;
    }
    string grade = args.count("grade") ? args.at("grade") : "";
    if (!grade.empty() && !gradeValid(grade)) { err = "ARG"; return false; }
    string order = args.count("sort") ? args.at("sort") : "id";
    if (order != "id" && order != "strength" && order != "service") {
        err = "ARG"; return false;
    }
    i64 limit = 100;
    if (args.count("limit") && !parseBounded(args.at("limit"), 1, 100, limit)) {
        err = "ARG"; return false;
    }
    lines = renderFilter(registry.allEntries(), vault, minimum, grade, order, limit);
    return true;
}

static bool handleReport(const map<string, string>& args, Registry& registry,
                         vector<string>& lines, string& err) {
    if (!ensureKeys(args, {}, {"top"}, err)) return false;
    i64 top = 3;
    if (args.count("top") && !parseBounded(args.at("top"), 0, 20, top)) {
        err = "ARG"; return false;
    }
    lines = renderReport(registry.allEntries(), registry.vaultCount(), top);
    return true;
}

static bool dispatch(const string& command, const map<string, string>& args,
                     Registry& registry, Journal& journal,
                     vector<string>& lines, bool& stop, string& err) {
    if (command == "REGISTER") return opRegister(registry, journal, args, lines, err);
    if (command == "UPDATE") return opUpdate(registry, journal, args, lines, err);
    if (command == "REMOVE") return opRemove(registry, journal, args, lines, err);
    if (command == "ANALYZE") return opAnalyze(registry, args, lines, err);
    if (command == "ROLLBACK") return opRollback(registry, journal, args, lines, err);
    if (command == "FILTER") return handleFilter(args, registry, lines, err);
    if (command == "REPORT") return handleReport(args, registry, lines, err);
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) { err = "SYNTAX"; return false; }
        stop = true;
        return true;
    }
    err = "SYNTAX";
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    string raw;
    while (getline(cin, raw)) {
        size_t first = raw.find_first_not_of(" \t\r\n");
        if (first == string::npos) continue;
        size_t last = raw.find_last_not_of(" \t\r\n");
        string line = raw.substr(first, last - first + 1);
        ParseResult parsed = parseLine(line);
        if (!parsed.ok) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        vector<string> lines;
        bool stop = false;
        string err;
        bool ok = dispatch(parsed.command, parsed.args, registry, journal, lines, stop, err);
        if (!ok) {
            cout << "ERR " << err << "\n";
        } else {
            for (const string& item : lines) cout << item << "\n";
        }
        if (stop) break;
    }
    return 0;
}
