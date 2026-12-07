#include "common.hpp"

using namespace std;
using namespace engine;

string engine::formatTask(const Task& task) {
    return string("TASK id=") + task.tid + " cat=" + task.cat + " status="
        + (task.done ? "done" : "open") + " est=" + to_string(task.est)
        + " spent=" + to_string(task.spent) + " due=" + to_string(task.due)
        + " done_at=" + to_string(task.doneAt)
        + " score=" + to_string(taskScore(task));
}

i64 engine::meanOf(const vector<i64>& values) {
    i64 total = 0;
    for (size_t index = 0; index < values.size(); ++index) {
        total += values[index];
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::medianOf(const vector<i64>& sorted) {
    size_t size = sorted.size();
    size_t mid = size / 2;
    if (size % 2 == 1) {
        return sorted[mid];
    }
    return (sorted[mid - 1] + sorted[mid]) / 2;
}

i64 engine::percentileOf(const vector<i64>& sorted, i64 percent) {
    size_t index = static_cast<size_t>(
        (static_cast<i64>(sorted.size()) - 1) * percent / 100);
    return sorted[index];
}

i64 engine::utilizationBps(i64 planned, i64 spent) {
    if (spent <= 0) {
        return 0;
    }
    return (planned * 10000) / spent;
}

Outcome engine::runReport(const Registry& registry, const Command& cmd) {
    rejectUnknown(cmd, vector<string>{"cat"});
    string wantCat;
    if (cmd.has("cat")) {
        wantCat = categoryOf(requireField(cmd, "cat"));
        if (wantCat.empty()) {
            throw ParseError(Status::BadArg);
        }
    }
    vector<Task> done;
    vector<Task> tasks = registry.all();
    for (size_t index = 0; index < tasks.size(); ++index) {
        if (!tasks[index].done) {
            continue;
        }
        if (!wantCat.empty() && tasks[index].cat != wantCat) {
            continue;
        }
        done.push_back(tasks[index]);
    }
    if (done.empty()) {
        return failure(Status::Empty);
    }
    vector<i64> scores;
    i64 totalEst = 0;
    i64 totalSpent = 0;
    i64 totalWeighted = 0;
    i64 ontime = 0;
    for (size_t index = 0; index < done.size(); ++index) {
        scores.push_back(taskScore(done[index]));
        totalEst += done[index].est;
        totalSpent += done[index].spent;
        totalWeighted += done[index].weighted;
        if (done[index].doneAt <= done[index].due) {
            ontime += 1;
        }
    }
    sort(scores.begin(), scores.end());
    Outcome outcome;
    outcome.lines.push_back("REPORT n=" + to_string(done.size())
                            + " mean=" + to_string(meanOf(scores))
                            + " median=" + to_string(medianOf(scores))
                            + " p90=" + to_string(percentileOf(scores, 90))
                            + " best=" + to_string(scores.back())
                            + " worst=" + to_string(scores.front())
                            + " util=" + to_string(utilizationBps(totalEst, totalSpent))
                            + " ontime=" + to_string(ontime)
                            + " focus=" + to_string(totalWeighted / (totalSpent > 0 ? totalSpent : 1)));
    for (size_t index = 0; index < 5; ++index) {
        string name = kCategories[index];
        if (!wantCat.empty() && name != wantCat) {
            continue;
        }
        vector<i64> rows;
        i64 catEst = 0;
        i64 catSpent = 0;
        for (size_t row = 0; row < done.size(); ++row) {
            if (done[row].cat != name) {
                continue;
            }
            rows.push_back(taskScore(done[row]));
            catEst += done[row].est;
            catSpent += done[row].spent;
        }
        if (rows.empty()) {
            continue;
        }
        sort(rows.begin(), rows.end());
        outcome.lines.push_back("CAT cat=" + name + " n=" + to_string(rows.size())
                                + " mean=" + to_string(meanOf(rows))
                                + " util=" + to_string(utilizationBps(catEst, catSpent)));
    }
    return outcome;
}
