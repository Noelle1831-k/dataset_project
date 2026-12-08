#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

enum class Cmd { Register, Answer, Inspect, Filter, Leaderboard, Rollback, Report };

struct CommandSpec {
    Cmd cmd;
    vector<string> required;
};

const map<string, CommandSpec>& command_table() {
    static const map<string, CommandSpec> table = {
        {"REGISTER", {Cmd::Register, {"id", "mode", "level", "seed"}}},
        {"ANSWER", {Cmd::Answer, {"id", "value", "latency"}}},
        {"INSPECT", {Cmd::Inspect, {"id"}}},
        {"FILTER", {Cmd::Filter, {"mode", "min_level", "max_level"}}},
        {"LEADERBOARD", {Cmd::Leaderboard, {"k", "by"}}},
        {"ROLLBACK", {Cmd::Rollback, {"n"}}},
        {"REPORT", {Cmd::Report, {}}},
    };
    return table;
}

const char* status_text(Status status) {
    switch (status) {
        case Status::Syntax:
            return "SYNTAX";
        case Status::BadArg:
            return "ARG";
        case Status::NotFound:
            return "NOT_FOUND";
        case Status::Duplicate:
            return "DUPLICATE";
        case Status::Journal:
            return "JOURNAL";
        default:
            return "";
    }
}

bool known_metric(const string& by) {
    return by == "ACCURACY" || by == "STREAK" || by == "ATTEMPTS";
}

Status run_command(OperationEngine& engine, Registry& registry, Cmd cmd,
                   const map<string, string>& args, vector<string>& out) {
    if (cmd == Cmd::Register) {
        string eid;
        if (lex_decode_id(args.at("id"), eid) != Status::Ok) {
            return Status::BadArg;
        }
        Mode mode;
        if (dom_parse_mode(args.at("mode"), mode) != Status::Ok) {
            return Status::BadArg;
        }
        i64 level = 0;
        if (lex_decode_int(args.at("level"), kMinLevel, kMaxLevel, level) != Status::Ok) {
            return Status::BadArg;
        }
        i64 seed = 0;
        if (lex_decode_int(args.at("seed"), kMinSeed, kMaxSeed, seed) != Status::Ok) {
            return Status::BadArg;
        }
        return engine.register_exercise(eid, mode, level, seed, out);
    }
    if (cmd == Cmd::Answer) {
        string eid;
        if (lex_decode_id(args.at("id"), eid) != Status::Ok) {
            return Status::BadArg;
        }
        i64 value = 0;
        if (lex_decode_int(args.at("value"), 1, kMaxItemValue, value) != Status::Ok) {
            return Status::BadArg;
        }
        i64 latency = 0;
        if (lex_decode_int(args.at("latency"), 0, kMaxLatency, latency) != Status::Ok) {
            return Status::BadArg;
        }
        return engine.answer(eid, value, latency, out);
    }
    if (cmd == Cmd::Inspect) {
        string eid;
        if (lex_decode_id(args.at("id"), eid) != Status::Ok) {
            return Status::BadArg;
        }
        const Exercise* exercise = reg_get(registry, eid);
        if (exercise == nullptr) {
            return Status::NotFound;
        }
        out.push_back(met_inspect_line(*exercise));
        return Status::Ok;
    }
    if (cmd == Cmd::Filter) {
        string mode = args.at("mode");
        if (mode != "ALL" && mode != "NOTE" && mode != "INTERVAL") {
            return Status::BadArg;
        }
        i64 low = 0;
        if (lex_decode_int(args.at("min_level"), kMinLevel, kMaxLevel, low) != Status::Ok) {
            return Status::BadArg;
        }
        i64 high = 0;
        if (lex_decode_int(args.at("max_level"), kMinLevel, kMaxLevel, high) != Status::Ok) {
            return Status::BadArg;
        }
        vector<Exercise> hits = srch_filter(registry, mode, low, high);
        ostringstream header;
        header << "OK FILTER count=" << static_cast<i64>(hits.size()) << " mode=" << mode
               << " min_level=" << low << " max_level=" << high;
        out.push_back(header.str());
        for (const Exercise& exercise : hits) {
            out.push_back(met_item_line(exercise));
        }
        return Status::Ok;
    }
    if (cmd == Cmd::Leaderboard) {
        string by = args.at("by");
        if (!known_metric(by)) {
            return Status::BadArg;
        }
        i64 k = 0;
        if (lex_decode_int(args.at("k"), 1, 10, k) != Status::Ok) {
            return Status::BadArg;
        }
        vector<RankRow> rows = srch_leaderboard(registry, k, by);
        ostringstream header;
        header << "OK LEADERBOARD by=" << by << " count=" << static_cast<i64>(rows.size());
        out.push_back(header.str());
        for (size_t index = 0; index < rows.size(); ++index) {
            out.push_back(met_rank_line(static_cast<i64>(index) + 1, rows[index]));
        }
        return Status::Ok;
    }
    if (cmd == Cmd::Rollback) {
        i64 steps = 0;
        if (lex_decode_int(args.at("n"), 1, 50, steps) != Status::Ok) {
            return Status::BadArg;
        }
        return engine.rollback(steps, out);
    }
    out.push_back(met_report_line(registry));
    return Status::Ok;
}

bool is_blank(const string& line) {
    return line.find_first_not_of(" \t\r\n\v\f") == string::npos;
}

}  // namespace

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string raw;
    bool stop = false;
    while (!stop && getline(cin, raw)) {
        if (is_blank(raw)) {
            continue;
        }
        vector<string> tokens;
        lex_tokenize(raw, tokens);
        if (tokens.empty()) {
            continue;
        }
        string name = tokens[0];
        if (name == "EXIT" || name == "QUIT") {
            if (tokens.size() != 1) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            cout << "OK EXIT\n";
            stop = true;
            continue;
        }
        map<string, CommandSpec>::const_iterator spec = command_table().find(name);
        if (spec == command_table().end()) {
            cout << "ERR UNKNOWN_CMD\n";
            continue;
        }
        vector<string> argument_tokens(tokens.begin() + 1, tokens.end());
        map<string, string> args;
        if (lex_parse_args(argument_tokens, spec->second.required, args) != Status::Ok) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        vector<string> out;
        Status status = run_command(engine, registry, spec->second.cmd, args, out);
        if (status != Status::Ok) {
            cout << "ERR " << status_text(status) << "\n";
            continue;
        }
        for (const string& line : out) {
            cout << line << "\n";
        }
    }
    return 0;
}
