#include "app.hpp"

Entry::Entry() : kind(""), before(), extra(0) {
}

Entry::Entry(const std::string& k, const Game& game, long long bonus)
    : kind(k), before(game.clone()), extra(bonus) {
}

History::History() : entries(), limit(512) {
}

void History::push(const Entry& entry) {
    entries.push_back(entry);
    if (entries.size() > limit) {
        entries.erase(entries.begin());
    }
}

bool History::pop(Entry& out) {
    if (entries.empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    return true;
}

std::size_t History::size() const {
    return entries.size();
}

bool History::empty() const {
    return entries.empty();
}

void History::clear() {
    entries.clear();
}

void record(App& app, const Entry& entry) {
    app.history.push(entry);
}

int rollback(App& app) {
    Entry entry;
    if (!app.history.pop(entry)) {
        throw MutationError("ERR EMPTY");
    }
    if (entry.kind == "add") {
        Game dropped;
        app.store.remove(entry.before.gid, dropped);
        return entry.before.gid;
    }
    if (entry.kind == "update") {
        app.store.replace(entry.before);
        return entry.before.gid;
    }
    if (entry.kind == "delete") {
        app.store.insert(entry.before);
        return entry.before.gid;
    }
    if (entry.kind == "goal") {
        Game* target = app.store.find(entry.before.gid);
        if (target != NULL) {
            target->goals -= entry.extra;
            if (target->goals < 0) {
                target->goals = 0;
            }
        }
        return entry.before.gid;
    }
    return 0;
}

std::size_t replay(App& app, const std::vector<Entry>& entries) {
    std::size_t applied = 0;
    for (std::size_t i = 0; i < entries.size(); ++i) {
        const Entry& item = entries[i];
        if (item.kind == "add") {
            applyAdd(app, item.before);
        } else if (item.kind == "delete") {
            Game dropped;
            app.store.remove(item.before.gid, dropped);
        } else if (item.kind == "goal") {
            applyGoal(app, item.before, item.extra);
        }
        applied += 1;
    }
    return applied;
}
