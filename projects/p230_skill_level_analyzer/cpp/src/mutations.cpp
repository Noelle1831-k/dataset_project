#include "app.hpp"

using namespace std;

static void guard_history(const History &history) {
    if (history.full()) {
        throw CommandError{"ERR CAP"};
    }
}

Skill create_skill(Store &store, History &history, const vector<string> &tokens) {
    int id = parse_positive(tokens[1]);
    string name = parse_name(tokens[2]);
    int attr = parse_bounded(tokens[3], 1, 100);
    int complexity = parse_bounded(tokens[4], 1, 100);
    int progression = parse_bounded(tokens[5], 1, 100);
    if (store.has(id)) {
        throw CommandError{"ERR DUP"};
    }
    if (store.size() >= MAX_SKILLS) {
        throw CommandError{"ERR CAP"};
    }
    guard_history(history);
    Skill record;
    record.id = id;
    record.name = name;
    record.attr = attr;
    record.complexity = complexity;
    record.progression = progression;
    if (!store.insert(record)) {
        throw CommandError{"ERR CAP"};
    }
    history.record_add(record);
    return record;
}

Skill update_skill(Store &store, History &history, const vector<string> &tokens, Skill &old) {
    int id = parse_positive(tokens[1]);
    int attr = parse_bounded(tokens[2], 1, 100);
    int complexity = parse_bounded(tokens[3], 1, 100);
    int progression = parse_bounded(tokens[4], 1, 100);
    if (!store.get(id, old)) {
        throw CommandError{"ERR NOT_FOUND"};
    }
    guard_history(history);
    Skill fresh = old;
    fresh.attr = attr;
    fresh.complexity = complexity;
    fresh.progression = progression;
    store.replace(fresh);
    history.record_update(old);
    return fresh;
}

Skill delete_skill(Store &store, History &history, const vector<string> &tokens) {
    int id = parse_positive(tokens[1]);
    Skill old;
    if (!store.get(id, old)) {
        throw CommandError{"ERR NOT_FOUND"};
    }
    guard_history(history);
    store.remove(id, old);
    history.record_delete(old);
    return old;
}
