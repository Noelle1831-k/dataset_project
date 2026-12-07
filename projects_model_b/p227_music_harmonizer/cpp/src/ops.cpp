#include "common.hpp"

using namespace std;
using namespace engine;

Outcome engine::failure(const string &code) {
    Outcome outcome;
    outcome.ok = false;
    outcome.lines.push_back("ERR " + code);
    return outcome;
}

Engine::Engine() : journal(registry) {}

i64 Engine::commit() {
    return journal.record(registry);
}

Outcome Engine::load(const string &id, i64 key, const string &style,
                     i64 level, const vector<i64> &notes) {
    if (registry.exists(id)) {
        return failure("EXISTS");
    }
    const Track track = build_track(id, key, style, level, notes);
    registry.add(track);
    const i64 version = commit();
    ostringstream out;
    out << "OK LOAD id=" << id << " version=" << version
        << " score=" << track.score << " harmony=" << track.harmony.size();
    return {true, {out.str()}};
}

Outcome Engine::harmonize(const string &id, const optional<i64> &level,
                          const optional<string> &style) {
    const Track *track = registry.get(id);
    if (track == nullptr) {
        return failure("NOT_FOUND");
    }
    const i64 next_level = level.value_or(track->level);
    const string next_style = style.value_or(track->style);
    const Track updated = build_track(id, track->key, next_style,
                                      next_level, track->notes);
    registry.add(updated);
    const i64 version = commit();
    ostringstream out;
    out << "OK HARMONIZE id=" << id << " version=" << version
        << " score=" << updated.score << " harmony=" << updated.harmony.size();
    return {true, {out.str()}};
}

Outcome Engine::update(const string &id, const Updates &edits) {
    const Track *track = registry.get(id);
    if (track == nullptr) {
        return failure("NOT_FOUND");
    }
    const i64 key = edits.key.value_or(track->key);
    const string style = edits.style.value_or(track->style);
    const i64 level = edits.level.value_or(track->level);
    const vector<i64> notes = edits.notes.value_or(track->notes);
    const Track updated = build_track(id, key, style, level, notes);
    registry.add(updated);
    const i64 version = commit();
    ostringstream out;
    out << "OK UPDATE id=" << id << " version=" << version
        << " score=" << updated.score << " harmony=" << updated.harmony.size();
    return {true, {out.str()}};
}

Outcome Engine::remove(const string &id) {
    if (!registry.remove(id)) {
        return failure("NOT_FOUND");
    }
    const i64 version = commit();
    ostringstream out;
    out << "OK REMOVE id=" << id << " version=" << version
        << " tracks=" << registry.count();
    return {true, {out.str()}};
}

Outcome Engine::rollback(i64 version) {
    if (!journal.restore(version, registry)) {
        return failure("RANGE");
    }
    ostringstream out;
    out << "OK ROLLBACK version=" << version << " tracks=" << registry.count();
    return {true, {out.str()}};
}
