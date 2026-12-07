#include "common.hpp"

using namespace std;
using namespace engine;

string Task::line() const {
    return "TASK id=" + to_string(taskId) + " pri=" + to_string(pri) +
           " dur=" + to_string(duration) + " slot=" + to_string(slot) +
           " status=" + status + " tag=" + tag + " title=" + title;
}

string Task::encode() const {
    return to_string(taskId) + "|" + to_string(pri) + "|" + to_string(duration) +
           "|" + to_string(slot) + "|" + status + "|" + tag + "|" + title;
}

Task engine::buildTask(i64 taskId, const unordered_map<string, string> &args) {
    requireKeys(args, {"title", "pri", "dur", "slot", "tag"}, 4);
    Task task;
    task.taskId = taskId;
    task.title = cleanWord(args.at("title"), 32);
    task.pri = parseUint(args.at("pri"), 1, 5);
    task.duration = parseUint(args.at("dur"), 1, 1440);
    task.slot = parseUint(args.at("slot"), 0, 1439);
    task.status = "pending";
    task.tag = args.count("tag") ? cleanWord(args.at("tag"), 16) : "general";
    return task;
}

size_t engine::applyUpdate(Task &task, const unordered_map<string, string> &args) {
    requireKeys(args, {"title", "pri", "dur", "slot", "tag", "status"}, 1);
    Task draft = task;
    if (args.count("title")) draft.title = cleanWord(args.at("title"), 32);
    if (args.count("pri")) draft.pri = parseUint(args.at("pri"), 1, 5);
    if (args.count("dur")) draft.duration = parseUint(args.at("dur"), 1, 1440);
    if (args.count("slot")) draft.slot = parseUint(args.at("slot"), 0, 1439);
    if (args.count("tag")) draft.tag = cleanWord(args.at("tag"), 16);
    if (args.count("status")) {
        draft.status = lowerAscii(args.at("status"));
        if (draft.status != "pending" && draft.status != "done") {
            throw EngineError(Status::BadArg);
        }
    }
    task = draft;
    return args.size();
}

Task engine::decodeTask(const string &record) {
    vector<string> fields;
    size_t start = 0;
    while (true) {
        size_t bar = record.find('|', start);
        fields.push_back(record.substr(start, bar - start));
        if (bar == string::npos) break;
        start = bar + 1;
    }
    if (fields.size() != 7) throw EngineError(Status::Syntax);
    Task task;
    task.taskId = stoll(fields[0]);
    task.pri = stoll(fields[1]);
    task.duration = stoll(fields[2]);
    task.slot = stoll(fields[3]);
    task.status = fields[4];
    task.tag = fields[5];
    task.title = fields[6];
    return task;
}
