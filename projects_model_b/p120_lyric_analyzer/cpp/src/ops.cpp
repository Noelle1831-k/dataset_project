#include "common.hpp"
namespace engine {
using namespace std;

vector<string> Operations::registerSong(const FieldMap& fields) {
    rejectUnknown(fields, {"id", "title", "artist", "genre", "bpm", "theme", "lyrics"});
    Song song = buildSong(fields);
    if (registry.has(song.sid)) throw Error(Status::Duplicate);
    if (registry.full()) throw Error(Status::Limit);
    journal.record(nullptr, song.sid);
    registry.put(song);
    return {"OK REGISTER id=" + song.sid};
}

vector<string> Operations::update(const FieldMap& fields) {
    rejectUnknown(fields, {"id", "title", "artist", "genre", "bpm", "theme", "lyrics"});
    string sid = textArg(fields, "id", true, 20);
    if (fields.values.size() == 1) throw Error(Status::BadArg);
    const Song* old = registry.get(sid);
    if (old == nullptr) throw Error(Status::NotFound);
    Song song = buildSong(fields, old);
    journal.record(old, sid);
    registry.put(song);
    return {"OK UPDATE id=" + sid};
}

vector<string> Operations::remove(const FieldMap& fields) {
    rejectUnknown(fields, {"id"});
    string sid = textArg(fields, "id", true, 20);
    const Song* old = registry.get(sid);
    if (old == nullptr) throw Error(Status::NotFound);
    journal.record(old, sid);
    registry.remove(sid);
    return {"OK REMOVE id=" + sid};
}

vector<string> Operations::rollback(const FieldMap& fields) {
    rejectUnknown(fields, {"steps"});
    i64 steps = intArg(fields, "steps", 1, 64);
    pair<i64, i64> result = journal.rollback(registry, steps);
    return {"OK ROLLBACK restored=" + to_string(result.first) +
            " remaining=" + to_string(result.second)};
}

} // namespace engine
