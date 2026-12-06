#include "app.hpp"

namespace fh {

bool kind_valid(const std::string &kind) {
    return kind == "W" || kind == "H" || kind == "SYS" || kind == "DIA";
}

bool value_in_range(const std::string &kind, int value) {
    if (kind == "W") {
        return value >= 200 && value <= 3000;
    }
    if (kind == "H") {
        return value >= 50 && value <= 250;
    }
    if (kind == "SYS") {
        return value >= 60 && value <= 260;
    }
    return value >= 30 && value <= 160;
}

static bool event_type_valid(const std::string &type) {
    return type == "M" || type == "R" || type == "X";
}

std::string member_add(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR E_ARGS";
    }
    const std::string &mid = args[2];
    const std::string &name = args[3];
    int age = 0;
    if (!is_member_id(mid)) {
        return "ERR E_ID";
    }
    if (!is_person_name(name)) {
        return "ERR E_NAME";
    }
    if (!parse_int(args[4], age)) {
        return "ERR E_ARGS";
    }
    if (age < 0 || age > 120) {
        return "ERR E_AGE";
    }
    if (find_member(st, mid) != nullptr) {
        return "ERR E_DUP";
    }
    if (member_count(st) >= MEMBER_LIMIT) {
        return "ERR E_FULL";
    }
    st.members[mid] = Member{mid, name, age};
    HistoryEntry entry;
    entry.type = "M_ADD";
    entry.mid = mid;
    push_history(st, entry);
    return "OK MEMBER " + mid;
}

std::string member_set(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR E_ARGS";
    }
    const std::string &mid = args[2];
    const std::string &name = args[3];
    int age = 0;
    if (!is_member_id(mid)) {
        return "ERR E_ID";
    }
    if (!is_person_name(name)) {
        return "ERR E_NAME";
    }
    if (!parse_int(args[4], age)) {
        return "ERR E_ARGS";
    }
    if (age < 0 || age > 120) {
        return "ERR E_AGE";
    }
    Member *current = find_member(st, mid);
    if (current == nullptr) {
        return "ERR E_NOENT";
    }
    HistoryEntry entry;
    entry.type = "M_SET";
    entry.mid = mid;
    entry.old_age = current->age;
    entry.name = current->name;
    push_history(st, entry);
    current->name = name;
    current->age = age;
    return "OK MEMBER " + mid;
}

std::string member_del(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR E_ARGS";
    }
    const std::string &mid = args[2];
    if (!is_member_id(mid)) {
        return "ERR E_ID";
    }
    Member *current = find_member(st, mid);
    if (current == nullptr) {
        return "ERR E_NOENT";
    }
    if (member_has_data(st, mid)) {
        return "ERR E_NOTEMPTY";
    }
    HistoryEntry entry;
    entry.type = "M_DEL";
    entry.mid = mid;
    entry.name = current->name;
    entry.age = current->age;
    push_history(st, entry);
    st.members.erase(mid);
    return "OK MEMBER " + mid;
}

std::string vital_add(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR E_ARGS";
    }
    const std::string &mid = args[1];
    const std::string &kind = args[2];
    int value = 0;
    if (!is_member_id(mid)) {
        return "ERR E_ID";
    }
    if (find_member(st, mid) == nullptr) {
        return "ERR E_NOENT";
    }
    if (!kind_valid(kind)) {
        return "ERR E_KIND";
    }
    if (!parse_int(args[3], value)) {
        return "ERR E_ARGS";
    }
    if (!value_in_range(kind, value)) {
        return "ERR E_VALUE";
    }
    if (vital_count(st) >= VITAL_LIMIT) {
        return "ERR E_FULL";
    }
    int seq = next_sequence(st);
    st.vitals.push_back(Vital{mid, kind, value, seq});
    HistoryEntry entry;
    entry.type = "V_ADD";
    entry.seq = seq;
    push_history(st, entry);
    return "OK VITAL " + mid + " " + kind + " " + std::to_string(value);
}

std::string goal_set(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR E_ARGS";
    }
    const std::string &mid = args[1];
    const std::string &kind = args[2];
    int target = 0;
    int deadline = 0;
    if (!is_member_id(mid)) {
        return "ERR E_ID";
    }
    if (find_member(st, mid) == nullptr) {
        return "ERR E_NOENT";
    }
    if (!kind_valid(kind)) {
        return "ERR E_KIND";
    }
    if (!parse_int(args[3], target) || !parse_int(args[4], deadline)) {
        return "ERR E_ARGS";
    }
    if (!value_in_range(kind, target)) {
        return "ERR E_VALUE";
    }
    if (deadline < 0 || deadline > 1000) {
        return "ERR E_DAY";
    }
    Goal *old = find_goal(st, mid, kind);
    if (old == nullptr && goal_count(st) >= GOAL_LIMIT) {
        return "ERR E_FULL";
    }
    HistoryEntry entry;
    entry.type = "G_SET";
    entry.mid = mid;
    entry.kind = kind;
    entry.had_old = old != nullptr;
    if (old != nullptr) {
        entry.old_target = old->target;
        entry.old_deadline = old->deadline;
    }
    push_history(st, entry);
    st.goals[goal_key(mid, kind)] = Goal{mid, kind, target, deadline};
    return "OK GOAL " + mid + " " + kind;
}

std::string event_add(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR E_ARGS";
    }
    const std::string &eid = args[1];
    const std::string &mid = args[2];
    const std::string &type = args[4];
    int day = 0;
    int duration = 0;
    if (!is_event_id(eid)) {
        return "ERR E_ID";
    }
    if (!is_member_id(mid)) {
        return "ERR E_ID";
    }
    if (!parse_int(args[3], day) || !parse_int(args[5], duration)) {
        return "ERR E_ARGS";
    }
    if (find_member(st, mid) == nullptr) {
        return "ERR E_NOENT";
    }
    if (day < 0 || day > 1000) {
        return "ERR E_DAY";
    }
    if (!event_type_valid(type)) {
        return "ERR E_TYPE";
    }
    if (duration < 5 || duration > 240) {
        return "ERR E_VALUE";
    }
    if (find_event(st, eid) != nullptr) {
        return "ERR E_DUP";
    }
    if (event_count(st) >= EVENT_LIMIT) {
        return "ERR E_FULL";
    }
    st.events[eid] = Event{eid, mid, day, type, duration, false, -1};
    HistoryEntry entry;
    entry.type = "E_ADD";
    entry.eid = eid;
    push_history(st, entry);
    return "OK EVENT " + eid;
}

std::string event_complete(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR E_ARGS";
    }
    const std::string &eid = args[1];
    int day = 0;
    if (!is_event_id(eid)) {
        return "ERR E_ID";
    }
    if (!parse_int(args[2], day)) {
        return "ERR E_ARGS";
    }
    Event *current = find_event(st, eid);
    if (current == nullptr) {
        return "ERR E_NOENT";
    }
    if (current->done) {
        return "ERR E_DONE";
    }
    if (day < 0 || day > 1000 || day < current->day) {
        return "ERR E_DAY";
    }
    HistoryEntry entry;
    entry.type = "E_DONE";
    entry.eid = eid;
    push_history(st, entry);
    current->done = true;
    current->done_day = day;
    return "OK DONE " + eid + " " + std::to_string(day);
}

}  // namespace fh
