#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> do_plan(const Registry &registry, const ArgMap &args) {
    const vector<string> allowed = {"day", "limit"};
    if (reject_unknown(args, allowed)) {
        return fail("ARG_SYNTAX");
    }
    if (!has_arg(args, "day")) {
        return fail("ARG_MISSING");
    }
    i64 day = 0;
    if (!decode_int(args.at("day"), day)) {
        return fail("ARG_TYPE");
    }
    if (!in_range(day, 0, 6)) {
        return fail("RANGE");
    }
    i64 limit = 3;
    if (has_arg(args, "limit") && !decode_int(args.at("limit"), limit)) {
        return fail("ARG_TYPE");
    }
    if (!in_range(limit, 1, 10)) {
        return fail("RANGE");
    }
    PlanResult plan = build_plan(select_for_plan(registry, day, limit));
    return render_plan(day, plan);
}

vector<string> do_report(const Registry &registry, const ArgMap &args) {
    const vector<string> allowed = {"day"};
    if (reject_unknown(args, allowed)) {
        return fail("ARG_SYNTAX");
    }
    i64 day = 0;
    bool scoped = false;
    if (has_arg(args, "day") && args.at("day") != "all") {
        if (!decode_int(args.at("day"), day)) {
            return fail("ARG_TYPE");
        }
        if (!in_range(day, 0, 6)) {
            return fail("RANGE");
        }
        scoped = true;
    }
    if (!scoped) {
        ReportStats stats = build_report(registry.all(), "all", static_cast<i64>(registry.days().size()));
        return {render_report(stats)};
    }
    ReportStats stats = build_report(registry.day_tasks(day), "d" + to_string(day), 1);
    return {render_report(stats)};
}

vector<string> do_leaderboard(const Registry &registry, const ArgMap &args) {
    const vector<string> allowed = {"k", "day"};
    if (reject_unknown(args, allowed)) {
        return fail("ARG_SYNTAX");
    }
    i64 limit = 3;
    bool has_day = false;
    i64 day_filter = 0;
    if (has_arg(args, "k") && !decode_int(args.at("k"), limit)) {
        return fail("ARG_TYPE");
    }
    if (!in_range(limit, 1, 10)) {
        return fail("RANGE");
    }
    if (has_arg(args, "day") && args.at("day") != "all") {
        if (!decode_int(args.at("day"), day_filter)) {
            return fail("ARG_TYPE");
        }
        if (!in_range(day_filter, 0, 6)) {
            return fail("RANGE");
        }
        has_day = true;
    }
    return render_leaderboard(leaderboard(registry, limit, has_day, day_filter));
}

vector<string> do_rollback(Journal &journal, Registry &registry, const ArgMap &args) {
    const vector<string> allowed = {"n"};
    if (reject_unknown(args, allowed)) {
        return fail("ARG_SYNTAX");
    }
    if (!has_arg(args, "n")) {
        return fail("ARG_MISSING");
    }
    i64 count = 0;
    if (!decode_int(args.at("n"), count)) {
        return fail("ARG_TYPE");
    }
    if (!in_range(count, 1, 50)) {
        return fail("RANGE");
    }
    i64 applied = journal.rollback(registry, count);
    return {string("OK ROLLBACK requested=") + to_string(count) + " applied=" + to_string(applied)
            + " size=" + to_string(static_cast<i64>(journal.size()))};
}

}  // namespace

int main(void) {
    Registry registry;
    Journal journal;
    Ops ops(registry, journal);
    string line;
    while (std::getline(cin, line)) {
        LexResult parsed = lex_line(line);
        if (parsed.bad) {
            cout << "ERR ARG_SYNTAX" << "\n";
            continue;
        }
        if (parsed.cmd.empty()) {
            continue;
        }
        if (parsed.cmd == "EXIT" || parsed.cmd == "QUIT") {
            break;
        }
        vector<string> lines;
        if (parsed.cmd == "REGISTER") {
            lines = ops.add_task(parsed.args);
        } else if (parsed.cmd == "UPDATE") {
            lines = ops.update(parsed.args);
        } else if (parsed.cmd == "REMOVE") {
            lines = ops.remove(parsed.args);
        } else if (parsed.cmd == "PLAN") {
            lines = do_plan(registry, parsed.args);
        } else if (parsed.cmd == "REPORT") {
            lines = do_report(registry, parsed.args);
        } else if (parsed.cmd == "LEADERBOARD") {
            lines = do_leaderboard(registry, parsed.args);
        } else if (parsed.cmd == "ROLLBACK") {
            lines = do_rollback(journal, registry, parsed.args);
        } else {
            lines = fail("UNKNOWN_CMD");
        }
        for (const string &output : lines) {
            cout << output << "\n";
        }
    }
    return 0;
}
