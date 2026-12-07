#include "app.hpp"

namespace app {

std::string cmdAdd(State &state, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR ARG";
    }
    long long id = 0;
    long long date = 0;
    long long steps = 0;
    long long sleep = 0;
    long long calories = 0;
    long long stress = 0;
    bool idOk = parseBounded(args[0], 1LL, 1000000000LL, id);
    bool dateOk = parseDate(args[1], date);
    bool stepsOk = parseBounded(args[2], 0LL, 100000LL, steps);
    bool sleepOk = parseBounded(args[3], 0LL, 1440LL, sleep);
    bool calOk = parseBounded(args[4], 0LL, 10000LL, calories);
    bool stressOk = parseBounded(args[5], 1LL, 10LL, stress);
    if (!idOk) {
        return "ERR ARG";
    }
    if (!dateOk) {
        return "ERR DATE";
    }
    if (!stepsOk || !sleepOk || !calOk || !stressOk) {
        return "ERR DOMAIN";
    }
    if (state.contains(id)) {
        return "ERR DUP";
    }
    Record record(id, date, steps, sleep, calories, stress);
    state.put(record);
    Action action;
    action.kind = "add";
    action.id = id;
    pushHistory(state, action);
    return "OK ADD " + std::to_string(id);
}

std::string cmdUpdate(State &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    long long id = 0;
    if (!parseInteger(args[0], id) || id < 1LL) {
        return "ERR ARG";
    }
    std::string field = fieldName(args[1]);
    if (field.empty()) {
        return "ERR ARG";
    }
    long long value = 0;
    if (!parseInteger(args[2], value)) {
        return "ERR ARG";
    }
    long long low = 0LL;
    long long high = 100000LL;
    if (field == "sleep") {
        high = 1440LL;
    } else if (field == "calories") {
        high = 10000LL;
    } else if (field == "stress") {
        low = 1LL;
        high = 10LL;
    }
    if (value < low || value > high) {
        return "ERR DOMAIN";
    }
    Record *record = state.get(id);
    if (record == nullptr) {
        return "ERR NOT_FOUND";
    }
    long long old = 0;
    if (field == "steps") {
        old = record->steps;
        record->steps = value;
    } else if (field == "sleep") {
        old = record->sleep;
        record->sleep = value;
    } else if (field == "calories") {
        old = record->calories;
        record->calories = value;
    } else {
        old = record->stress;
        record->stress = value;
    }
    Action action;
    action.kind = "update";
    action.id = id;
    action.field = field;
    action.oldValue = old;
    pushHistory(state, action);
    return "OK UPDATE " + std::to_string(id) + " " + field +
           " " + std::to_string(value);
}

std::string cmdDel(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    long long id = 0;
    if (!parseInteger(args[0], id) || id < 1LL) {
        return "ERR ARG";
    }
    Record *record = state.get(id);
    if (record == nullptr) {
        return "ERR NOT_FOUND";
    }
    Record saved = *record;
    state.remove(id);
    Action action;
    action.kind = "del";
    action.saved = saved;
    pushHistory(state, action);
    return "OK DEL " + std::to_string(id);
}

}
