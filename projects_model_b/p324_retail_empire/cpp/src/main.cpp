#include "common.hpp"
#include <exception>
#include <iostream>

namespace engine {
using namespace std;

namespace {
vector<string> handle_report(Registry &reg, const vector<string> &args) {
    if (args.empty()) return {"ERR ARG"};
    string mode = args[0];
    transform(mode.begin(), mode.end(), mode.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    if (mode == "ALL" && args.size() == 1) return srch_all_report(reg);
    if (mode == "STATS" && args.size() == 1) return {met_stats_line(reg)};
    if (mode == "STORE" && args.size() == 2) {
        Store *store = reg.find(args[1]);
        if (store == nullptr) return {"ERR NOT_FOUND"};
        vector<string> lines = {met_store_line(*store)};
        vector<string> items = srch_inventory_lines(*store);
        lines.insert(lines.end(), items.begin(), items.end());
        return lines;
    }
    if (mode == "REGION" && args.size() == 2) return srch_region_report(reg, args[1]);
    if (mode == "RANK" && (args.size() == 1 || args.size() == 2)) {
        i64 limit = 3;
        if (args.size() == 2 && !lex_parse_i64(args[1], 1, 20, limit)) return {"ERR ARG"};
        return srch_rank_report(reg, static_cast<int>(limit));
    }
    return {"ERR ARG"};
}

vector<string> handle_undo(Registry &reg, Journal &journal, const vector<string> &args) {
    if (args.size() > 1) return {"ERR ARG"};
    i64 count = 1;
    if (args.size() == 1 && !lex_parse_i64(args[0], 1, 100, count)) return {"ERR ARG"};
    if (journal.size() == 0) return {"ERR EMPTY"};
    if (count > static_cast<i64>(journal.size())) return {"ERR RANGE"};
    vector<JournalEntry> retained = journal.rollback(static_cast<int>(count));
    if (!ops_rebuild(reg, retained)) return {"ERR STATE"};
    return {"OK UNDO REMOVED=" + to_string(count) + " HISTORY=" + to_string(journal.size())};
}

bool is_mutation(const string &cmd) {
    return cmd == "OPEN" || cmd == "BUY" || cmd == "PRICE" ||
           cmd == "CAMPAIGN" || cmd == "STEP";
}

bool route(Registry &reg, Journal &journal, const string &line,
           vector<string> &lines, bool &stop) {
    Parsed parsed = lex_parse_line(line);
    if (!parsed.ok) {
        lines = {"ERR " + parsed.code};
        return true;
    }
    if (parsed.cmd == "EXIT" || parsed.cmd == "QUIT") {
        if (!parsed.args.empty()) {
            lines = {"ERR ARG"};
            return true;
        }
        stop = true;
        return true;
    }
    if (is_mutation(parsed.cmd)) {
        Result result = ops_apply_mutation(reg, parsed, &journal, true);
        lines = {result.ok ? result.line : "ERR " + result.code};
        return true;
    }
    if (parsed.cmd == "UNDO") {
        lines = handle_undo(reg, journal, parsed.args);
        return true;
    }
    if (parsed.cmd == "REPORT") {
        lines = handle_report(reg, parsed.args);
        return true;
    }
    lines = {"ERR STATE"};
    return true;
}
} // namespace

int run_cli() {
    Registry reg;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        vector<string> lines;
        bool stop = false;
        try {
            route(reg, journal, line, lines, stop);
        } catch (const exception &) {
            lines = {"ERR STATE"};
        } catch (...) {
            lines = {"ERR STATE"};
        }
        for (const string &text : lines) cout << text << '\n';
        if (stop) break;
    }
    return 0;
}
} // namespace engine

int main() {
    return engine::run_cli();
}
