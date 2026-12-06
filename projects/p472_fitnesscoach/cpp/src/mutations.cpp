#include "app.hpp"

std::vector<std::string> cmdEx(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 8) {
        return {"ERR ARG"};
    }
    const std::string &eid = args[1];
    const std::string &name = args[2];
    if (!isWord(eid) || !isWord(name)) {
        return {"ERR ARG"};
    }
    if (muscleRank(args[3]) >= static_cast<int>(MUSCLES.size()) || equipIndex(args[4]) < 0) {
        return {"ERR ARG"};
    }
    int duration = 0;
    int intensity = 0;
    int cal = 0;
    if (!parseInteger(args[5], 1, 240, duration) ||
        !parseInteger(args[6], 1, 5, intensity) ||
        !parseInteger(args[7], 1, 100, cal)) {
        return {"ERR ARG"};
    }
    if (findEx(state, eid) != nullptr) {
        return {"ERR DUP"};
    }
    Exercise item;
    item.eid = eid;
    item.name = name;
    item.muscle = args[3];
    item.equip = args[4];
    item.duration = duration;
    item.intensity = intensity;
    item.cal = cal;
    state.exercises.push_back(item);
    UndoRec rec;
    rec.kind = 0;
    rec.key = eid;
    state.undo.push_back(rec);
    return {"OK EX " + eid};
}

std::vector<std::string> cmdUsr(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return {"ERR ARG"};
    }
    const std::string &uid = args[1];
    if (!isWord(uid)) {
        return {"ERR ARG"};
    }
    bool knownGoal = false;
    for (std::size_t i = 0; i < GOALS.size(); ++i) {
        if (GOALS[i] == args[2]) {
            knownGoal = true;
        }
    }
    if (!knownGoal) {
        return {"ERR ARG"};
    }
    int level = 0;
    int mask = 0;
    int duration = 0;
    if (!parseInteger(args[3], 1, 3, level) || !parseEquipList(args[4], mask) ||
        !parseInteger(args[5], 10, 600, duration)) {
        return {"ERR ARG"};
    }
    User *user = findUser(state, uid);
    UndoRec rec;
    rec.kind = 2;
    rec.key = uid;
    if (user == nullptr) {
        User fresh;
        fresh.uid = uid;
        state.users.push_back(fresh);
        user = &state.users.back();
        rec.hasPrev = false;
    } else {
        rec.hasPrev = true;
        rec.prevGoal = user->goal;
        rec.prevLevel = user->level;
        rec.prevMask = user->equipMask;
        rec.prevDuration = user->maxDuration;
    }
    state.undo.push_back(rec);
    user->goal = args[2];
    user->level = level;
    user->equipMask = mask;
    user->maxDuration = duration;
    return {"OK USR " + uid};
}

std::vector<std::string> cmdLog(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return {"ERR ARG"};
    }
    User *user = findUser(state, args[1]);
    if (user == nullptr) {
        return {"ERR NOUSER"};
    }
    Exercise *exercise = findEx(state, args[2]);
    if (exercise == nullptr) {
        return {"ERR NOEX"};
    }
    int minutes = 0;
    if (!parseInteger(args[3], 1, exercise->duration, minutes)) {
        return {"ERR RANGE"};
    }
    int calories = minutes * exercise->cal;
    state.seq += 1;
    Session session;
    session.exId = args[2];
    session.muscle = exercise->muscle;
    session.minutes = minutes;
    session.calories = calories;
    user->sessions.push_back(session);
    user->totalMin += minutes;
    user->totalCal += calories;
    UndoRec rec;
    rec.kind = 3;
    rec.key = args[1];
    state.undo.push_back(rec);
    return {"OK LOG " + args[1] + " " + args[2] + " " + std::to_string(minutes) + " " +
            std::to_string(calories) + " " + std::to_string(user->sessions.size())};
}

std::vector<std::string> cmdDel(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR ARG"};
    }
    Exercise *exercise = findEx(state, args[1]);
    if (exercise == nullptr) {
        return {"ERR NOEX"};
    }
    UndoRec rec;
    rec.kind = 1;
    rec.key = args[1];
    rec.ex = *exercise;
    state.undo.push_back(rec);
    removeEx(state, args[1]);
    return {"OK DEL " + args[1]};
}
