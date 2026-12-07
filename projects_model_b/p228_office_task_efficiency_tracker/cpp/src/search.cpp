#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const i64 kLimitMax = 4096;

string toLower(const string& text) {
    string out = text;
    for (size_t index = 0; index < out.size(); ++index) {
        out[index] = static_cast<char>(tolower(static_cast<unsigned char>(out[index])));
    }
    return out;
}

bool byEff(const Task& a, const Task& b) {
    i64 scoreA = taskScore(a);
    i64 scoreB = taskScore(b);
    if (scoreA != scoreB) {
        return scoreA > scoreB;
    }
    if (a.spent != b.spent) {
        return a.spent < b.spent;
    }
    return a.tid < b.tid;
}

bool bySpent(const Task& a, const Task& b) {
    if (a.spent != b.spent) {
        return a.spent > b.spent;
    }
    return a.tid < b.tid;
}

bool byDue(const Task& a, const Task& b) {
    if (a.due != b.due) {
        return a.due < b.due;
    }
    return a.tid < b.tid;
}

bool byId(const Task& a, const Task& b) {
    return a.tid < b.tid;
}
}  // namespace

Selection engine::selectTasks(const Registry& registry, const Command& cmd) {
    rejectUnknown(cmd, vector<string>{"id", "cat", "status", "sort", "k"});
    const string* wantId = cmd.find("id");
    if (wantId != nullptr && !isValidId(*wantId)) {
        throw ParseError(Status::BadArg);
    }
    string wantCat;
    if (cmd.has("cat")) {
        wantCat = categoryOf(requireField(cmd, "cat"));
        if (wantCat.empty()) {
            throw ParseError(Status::BadArg);
        }
    }
    string mode = "id";
    if (cmd.has("sort")) {
        mode = toLower(requireField(cmd, "sort"));
        if (mode != "id" && mode != "eff" && mode != "spent" && mode != "due") {
            throw ParseError(Status::BadArg);
        }
    }
    string status = "all";
    if (cmd.has("status")) {
        status = toLower(requireField(cmd, "status"));
        if (status != "open" && status != "done" && status != "all") {
            throw ParseError(Status::BadArg);
        }
    }
    i64 limit = optionalInt(cmd, "k", 1, kLimitMax, kLimitMax);
    Selection result;
    vector<Task> tasks = registry.all();
    for (size_t index = 0; index < tasks.size(); ++index) {
        const Task& task = tasks[index];
        if (wantId != nullptr && task.tid != *wantId) {
            continue;
        }
        if (!wantCat.empty() && task.cat != wantCat) {
            continue;
        }
        if (status == "open" && task.done) {
            continue;
        }
        if (status == "done" && !task.done) {
            continue;
        }
        result.matched.push_back(task);
    }
    if (mode == "eff") {
        sort(result.matched.begin(), result.matched.end(), byEff);
    } else if (mode == "spent") {
        sort(result.matched.begin(), result.matched.end(), bySpent);
    } else if (mode == "due") {
        sort(result.matched.begin(), result.matched.end(), byDue);
    } else {
        sort(result.matched.begin(), result.matched.end(), byId);
    }
    size_t keep = static_cast<size_t>(limit);
    size_t take = result.matched.size() < keep ? result.matched.size() : keep;
    for (size_t index = 0; index < take; ++index) {
        result.shown.push_back(result.matched[index]);
    }
    return result;
}

Outcome engine::runFilter(const Registry& registry, const Command& cmd) {
    Selection selection = selectTasks(registry, cmd);
    Outcome outcome;
    for (size_t index = 0; index < selection.shown.size(); ++index) {
        outcome.lines.push_back(formatTask(selection.shown[index]));
    }
    outcome.lines.push_back("TOTAL matched=" + to_string(selection.matched.size())
                            + " shown=" + to_string(selection.shown.size()));
    return outcome;
}
