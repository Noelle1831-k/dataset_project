#include "common.hpp"

using namespace std;
using namespace engine;

struct Dispatch {
    vector<string> lines;
    bool stop = false;
};

static vector<string> fail(const string &code) {
    return {"ERR " + code};
}

static string upper_copy(string value) {
    for (char &ch : value) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return value;
}

static Dispatch handle(OperationEngine &engine, ClipRegistry &registry,
                       const ParsedLine &parsed) {
    const string &command = parsed.command;
    const auto &pairs = parsed.pairs;
    if (command == "EXIT" || command == "QUIT") return Dispatch{{}, true};
    try {
        if (command == "REGISTER") {
            reject_keys(pairs, {"id", "dur", "quality", "motion", "tilt"});
            const string cid = lex_id(pairs);
            const i64 duration = require_range(lex_int(pairs, "dur"), 1000, 600000);
            const i64 quality = require_range(lex_int(pairs, "quality"), 0, 100);
            const i64 motion = require_range(lex_int(pairs, "motion"), 0, 100);
            const i64 tilt = require_range(lex_int(pairs, "tilt"), 0, 100);
            return Dispatch{engine.register_clip(cid, duration, quality, motion, tilt), false};
        }
        if (command == "UPDATE") {
            reject_keys(pairs, {"id", "quality", "motion", "tilt"});
            const string cid = lex_id(pairs);
            optional<i64> quality;
            optional<i64> motion;
            optional<i64> tilt;
            if (pairs.count("quality") != 0) quality = require_range(lex_int(pairs, "quality"), 0, 100);
            if (pairs.count("motion") != 0) motion = require_range(lex_int(pairs, "motion"), 0, 100);
            if (pairs.count("tilt") != 0) tilt = require_range(lex_int(pairs, "tilt"), 0, 100);
            if (!quality && !motion && !tilt) throw ProtocolError{"ARG"};
            return Dispatch{engine.update(cid, quality, motion, tilt), false};
        }
        if (command == "REMOVE") {
            reject_keys(pairs, {"id"});
            return Dispatch{engine.remove(lex_id(pairs)), false};
        }
        if (command == "ROLLBACK") {
            reject_keys(pairs, {"n"});
            return Dispatch{engine.rollback(require_range(lex_int(pairs, "n"), 1, 64)), false};
        }
        if (command == "FILTER") {
            reject_keys(pairs, {"qmin", "qmax", "dmax", "action", "sort", "order", "k"});
            FilterOptions options;
            options.qmin = require_range(lex_int(pairs, "qmin", false, 0), 0, 100);
            options.qmax = require_range(lex_int(pairs, "qmax", false, 100), 0, 100);
            options.dmax = require_range(lex_int(pairs, "dmax", false, 600000), 1, 600000);
            const string action = lex_enum(pairs, "action",
                {"trim", "color_boost", "stabilize", "reframe", "keep", "balance"},
                false, "");
            options.action = action.empty() ? "" : upper_copy(action);
            options.sort_key = lex_enum(pairs, "sort", SORTS, false, "score");
            options.descending = lex_enum(pairs, "order", {"asc", "desc"}, false, "desc") == "desc";
            options.limit = require_range(lex_int(pairs, "k", false, 100), 0, 100);
            return Dispatch{filter_lines(registry.all(), options), false};
        }
        if (command == "LEADERBOARD") {
            reject_keys(pairs, {"k", "metric", "order"});
            const i64 limit = require_range(lex_int(pairs, "k"), 1, 50);
            const string metric = lex_enum(pairs, "metric", METRICS, false, "score");
            const bool descending = lex_enum(pairs, "order", {"asc", "desc"}, false, "desc") == "desc";
            vector<string> rows = leaderboard(registry.all(), limit, metric, descending);
            vector<string> lines = {"COUNT " + to_string(rows.size())};
            lines.insert(lines.end(), rows.begin(), rows.end());
            return Dispatch{lines, false};
        }
        if (command == "REPORT") {
            if (!pairs.empty()) throw ProtocolError{"ARG"};
            return Dispatch{report_lines(registry.all()), false};
        }
        return Dispatch{fail("CMD"), false};
    } catch (const ProtocolError &error) {
        return Dispatch{fail(error.code), false};
    }
}

int main() {
    ClipRegistry registry;
    OperationEngine engine(registry);
    string line;
    while (getline(cin, line)) {
        try {
            const ParsedLine parsed = lex_line(line);
            if (parsed.command.empty()) continue;
            const Dispatch result = handle(engine, registry, parsed);
            for (const string &output : result.lines) cout << output << '\n';
            if (result.stop) break;
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
