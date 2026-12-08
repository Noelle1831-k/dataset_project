#include "common.hpp"
using namespace std;
using namespace engine;

Task engine::dom_build(const Args &args, const Task *base) {
    Task task;
    if (args.count("id")) task.id = lex_id(args.at("id"));
    else if (base != nullptr) task.id = base->id;
    else throw CliError("SYNTAX");
    auto read = [&](const string &key, int lo, int hi, int fallback) -> int {
        if (args.count(key)) return lex_int(args.at(key), lo, hi);
        if (base != nullptr) return fallback;
        throw CliError("SYNTAX");
    };
    task.pri = read("pri", 1, 5, base ? base->pri : 0);
    task.start = read("start", 0, 1000, base ? base->start : 0);
    task.dur = read("dur", 1, 500, base ? base->dur : 0);
    if (args.count("done")) task.done = lex_int(args.at("done"), 0, 1);
    else task.done = base ? base->done : 0;
    if (task.pri < 1 || task.pri > 5) throw CliError("PRI");
    if (task.start < 0 || task.start > 1000) throw CliError("START");
    if (task.dur < 1 || task.dur > 500) throw CliError("DUR");
    if (task.done != 0 && task.done != 1) throw CliError("DONE");
    return task;
}

int engine::dom_score(const Task &task) {
    return (6 - task.pri) * 120 + (1000 - task.start) / 10 + (500 - task.dur) / 5;
}

bool engine::dom_overlaps(const Task &left, const Task &right) {
    return left.start < right.start + right.dur && right.start < left.start + left.dur;
}
