#include "common.hpp"
using namespace std;
using namespace engine;

static const vector<string> kEditable = {
    "title", "artist", "genre", "mood", "bpm", "duration", "energy", "rating"
};
static const vector<string> kRegisterKeys = {
    "id", "title", "artist", "genre", "mood", "bpm", "duration", "energy", "rating"
};

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::register_song(const Command& command) {
    lex_enforce(command, kRegisterKeys, kRegisterKeys);
    Song song;
    song.id = lex_text(command, "id");
    song.title = lex_text(command, "title");
    song.artist = lex_text(command, "artist");
    song.genre = lex_text(command, "genre");
    song.mood = lex_text(command, "mood");
    song.bpm = lex_int(command, "bpm", 40, 200, true);
    song.duration = lex_int(command, "duration", 10, 600, true);
    song.energy = lex_int(command, "energy", 0, 100, true);
    song.rating = lex_int(command, "rating", 0, 100, true);
    if (registry_.contains(song.id)) throw EngineError("DUPLICATE");
    Song checked = dom_checked(song);
    registry_.put(checked);
    journal_.record("REGISTER", checked.id, nullptr);
    return "OK REGISTER id=" + checked.id;
}

string OperationEngine::update_song(const Command& command) {
    if (!command.has("id") || command.fields.size() < 2) throw EngineError("SYNTAX");
    vector<string> allowed = {"id"};
    allowed.insert(allowed.end(), kEditable.begin(), kEditable.end());
    lex_enforce(command, allowed);
    string id = lex_text(command, "id");
    const Song* found = registry_.find(id);
    if (found == nullptr) throw EngineError("NOT_FOUND");
    Song edited = *found;
    i64 count = 0;
    for (const string& field : kEditable) {
        if (!command.has(field)) continue;
        if (field == "title" || field == "artist" || field == "genre" || field == "mood") {
            edited = dom_edit(edited, field, lex_text(command, field));
        } else if (field == "bpm") {
            edited = dom_edit(edited, field, lex_int(command, field, 40, 200, true));
        } else if (field == "duration") {
            edited = dom_edit(edited, field, lex_int(command, field, 10, 600, true));
        } else {
            edited = dom_edit(edited, field, lex_int(command, field, 0, 100, true));
        }
        ++count;
    }
    journal_.record("UPDATE", id, found);
    registry_.put(edited);
    return "OK UPDATE id=" + id + " fields=" + to_string(count);
}

string OperationEngine::remove_song(const Command& command) {
    lex_enforce(command, {"id"}, {"id"});
    string id = lex_text(command, "id");
    const Song* found = registry_.find(id);
    if (found == nullptr) throw EngineError("NOT_FOUND");
    Song removed = *found;
    registry_.erase(id, removed);
    journal_.record("REMOVE", id, &removed);
    return "OK REMOVE id=" + id;
}

string OperationEngine::rollback(const Command& command) {
    lex_enforce(command, {"steps"}, {"steps"});
    int steps = static_cast<int>(lex_int(command, "steps", 1, 1000, true));
    int reverted = journal_.replay(registry_, steps);
    return "ROLLBACK reverted=" + to_string(reverted) +
           " remaining=" + to_string(journal_.remaining());
}
