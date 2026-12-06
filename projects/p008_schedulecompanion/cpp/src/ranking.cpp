#include "app.hpp"

using namespace std;

int recommendScore(const Task &task) {
    int bonus = task.duration <= 60 ? 50 : 0;
    return task.priority * 1000 + (100 - task.progress) * 5 + bonus;
}

static bool lessRecommend(const Task *left, const Task *right) {
    int leftScore = recommendScore(*left);
    int rightScore = recommendScore(*right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration;
    }
    return left->id < right->id;
}

void doRecommend(Engine &engine, const vector<string> &args) {
    if (args.size() != 1) {
        engine.emit("ERR ARGS");
        return;
    }
    int k = 0;
    if (!parseInt(args[0], k) || k < 0) {
        engine.emit("ERR BAD_INT");
        return;
    }
    vector<Task *> ordered = orderedTasks(engine.store);
    sort(ordered.begin(), ordered.end(), lessRecommend);
    int limit = k < (int)ordered.size() ? k : (int)ordered.size();
    engine.emit("RECOMMEND " + to_string(limit));
    for (int rank = 0; rank < limit; rank++) {
        const Task &task = *ordered[(size_t)rank];
        engine.emit("REC " + to_string(rank + 1) + " " + to_string(task.id) + " " +
                    to_string(recommendScore(task)) + " " + task.title);
    }
}
