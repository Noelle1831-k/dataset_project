#include "app.hpp"

using namespace std;

static const int BUCKET = 120;
static const int BUCKETS = 12;

int averageHundredths(long long total, int count) {
    if (count <= 0) {
        return 0;
    }
    return (int)((total * 100 + count / 2) / count);
}

string formatAverage(long long total, int count) {
    int value = averageHundredths(total, count);
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%d.%02d", value / 100, value % 100);
    return string(buffer);
}

static void loadBuckets(const vector<Task *> &tasks, int *counts) {
    for (int i = 0; i < BUCKETS; i++) {
        counts[i] = 0;
    }
    for (size_t i = 0; i < tasks.size(); i++) {
        if (tasks[i]->slot <= 0) {
            continue;
        }
        int index = tasks[i]->slot / BUCKET;
        if (index >= BUCKETS) {
            index = BUCKETS - 1;
        }
        counts[index] += 1;
    }
}

static void busiest(const int *counts, int &minute, int &best) {
    int index = -1;
    best = 0;
    for (int i = 0; i < BUCKETS; i++) {
        if (counts[i] > best) {
            best = counts[i];
            index = i;
        }
    }
    minute = index >= 0 ? index * BUCKET : 0;
}

void doStats(Engine &engine, const vector<string> &args) {
    if (!args.empty()) {
        engine.emit("ERR ARGS");
        return;
    }
    vector<Task *> tasks = orderedTasks(engine.store);
    long long totalPriority = 0;
    long long totalProgress = 0;
    int totalDuration = 0;
    int allocated = 0;
    int counts[4] = {0, 0, 0, 0};
    for (size_t i = 0; i < tasks.size(); i++) {
        const Task &task = *tasks[i];
        totalPriority += task.priority;
        totalProgress += task.progress;
        totalDuration += task.duration;
        string status = taskStatus(task);
        if (status == "plan") {
            counts[0] += 1;
        } else if (status == "active") {
            counts[1] += 1;
        } else if (status == "progressing") {
            counts[2] += 1;
        } else {
            counts[3] += 1;
        }
        if (task.slot > 0) {
            allocated += 1;
        }
    }
    int count = (int)tasks.size();
    engine.emit("STATS " + to_string(count) + " " + formatAverage(totalPriority, count) + " " +
                formatAverage(totalProgress, count) + " " + to_string(totalDuration) + " " +
                to_string(allocated));
    engine.emit("S plan=" + to_string(counts[0]) + " active=" + to_string(counts[1]) +
                " progressing=" + to_string(counts[2]) + " done=" + to_string(counts[3]));
}

void doReport(Engine &engine, const vector<string> &args) {
    if (!args.empty()) {
        engine.emit("ERR ARGS");
        return;
    }
    int counts[BUCKETS];
    vector<Task *> tasks = orderedTasks(engine.store);
    loadBuckets(tasks, counts);
    engine.emit("REPORT " + to_string(BUCKETS));
    for (int i = 0; i < BUCKETS; i++) {
        engine.emit("LOAD " + to_string(i * BUCKET) + " " + to_string(counts[i]));
    }
    int minute = 0;
    int best = 0;
    busiest(counts, minute, best);
    engine.emit("BUSIEST " + to_string(minute) + " " + to_string(best));
}
