#include "app.hpp"

#include <string>
#include <vector>

std::string cmd_add(Store &store, History &history, const std::vector<std::string> &argv) {
    need_args(argv, 5);
    std::string rid = parse_id(argv[0]);
    std::string name = parse_name(argv[1]);
    int duration = parse_int(argv[2], 1, 1440);
    int priority = parse_int(argv[3], 1, 5);
    int energy = parse_int(argv[4], 1, 100);
    if (store.has(rid)) {
        throw AppError("ERR DUP");
    }
    history.record("ADD", store);
    store.insert(Routine(rid, name, duration, priority, energy));
    return "OK ADD " + rid;
}

std::string cmd_update(Store &store, History &history, const std::vector<std::string> &argv) {
    need_args(argv, 4);
    Routine &item = store.get(argv[0]);
    int duration = parse_int(argv[1], 1, 1440);
    int priority = parse_int(argv[2], 1, 5);
    int energy = parse_int(argv[3], 1, 100);
    history.record("UPD", store);
    item.duration = duration;
    item.priority = priority;
    item.energy = energy;
    store.touch();
    return "OK UPD " + item.rid;
}

std::string cmd_delete(Store &store, History &history, const std::vector<std::string> &argv) {
    need_args(argv, 1);
    std::string rid = parse_id(argv[0]);
    if (!store.has(rid)) {
        throw AppError("ERR MISS");
    }
    history.record("DEL", store);
    store.remove(rid);
    return "OK DEL " + rid;
}

std::string cmd_log(Store &store, History &history, const std::vector<std::string> &argv) {
    need_args(argv, 3);
    Routine &item = store.get(argv[0]);
    bool completed = parse_status(argv[1]);
    int actual = parse_int(argv[2], 0, 1440);
    history.record("LOG", store);
    if (completed) {
        item.ok += 1;
        item.streak += 1;
        item.total_min += actual;
    } else {
        item.skip += 1;
        item.streak = 0;
    }
    return "OK LOG " + item.rid + " " + std::to_string(item.streak);
}

std::string cmd_undo(Store &store, History &history) {
    std::string label;
    if (!history.undo(store, label)) {
        throw AppError("ERR EMPTY");
    }
    return "OK UNDO " + label;
}
