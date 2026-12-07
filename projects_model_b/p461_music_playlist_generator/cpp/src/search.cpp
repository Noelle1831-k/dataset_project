#include "common.hpp"
using namespace std;
using namespace engine;

struct Predicate {
    bool has_genre = false;
    bool has_mood = false;
    bool has_min_rating = false;
    bool has_max_bpm = false;
    bool has_limit = false;
    string genre;
    string mood;
    i64 min_rating = 0;
    i64 max_bpm = 0;
    i64 limit = 0;
    string sort = "id";
    string order = "asc";
};

static Predicate parse_filter(const Command& command) {
    vector<string> allowed = {"genre", "mood", "min_rating", "max_bpm", "sort", "order", "limit"};
    lex_enforce(command, allowed);
    Predicate predicate;
    if (command.has("genre")) {
        predicate.genre = lex_text(command, "genre");
        if (!dom_genre(predicate.genre)) throw EngineError("BAD_ARG");
        predicate.has_genre = true;
    }
    if (command.has("mood")) {
        predicate.mood = lex_text(command, "mood");
        if (!dom_mood(predicate.mood)) throw EngineError("BAD_ARG");
        predicate.has_mood = true;
    }
    if (command.has("min_rating")) {
        predicate.min_rating = lex_int(command, "min_rating", 0, 100, true);
        predicate.has_min_rating = true;
    }
    if (command.has("max_bpm")) {
        predicate.max_bpm = lex_int(command, "max_bpm", 40, 200, true);
        predicate.has_max_bpm = true;
    }
    if (command.has("limit")) {
        predicate.limit = lex_int(command, "limit", 1, 1000, true);
        predicate.has_limit = true;
    }
    if (command.has("sort")) predicate.sort = lex_text(command, "sort");
    if (command.has("order")) predicate.order = lex_text(command, "order");
    vector<string> sorts = {"id", "bpm", "rating", "duration", "title"};
    if (find(sorts.begin(), sorts.end(), predicate.sort) == sorts.end()) {
        throw EngineError("BAD_ARG");
    }
    if (predicate.order != "asc" && predicate.order != "desc") throw EngineError("BAD_ARG");
    return predicate;
}

static bool matches(const Song& song, const Predicate& predicate) {
    if (predicate.has_genre && song.genre != predicate.genre) return false;
    if (predicate.has_mood && song.mood != predicate.mood) return false;
    if (predicate.has_min_rating && song.rating < predicate.min_rating) return false;
    if (predicate.has_max_bpm && song.bpm > predicate.max_bpm) return false;
    return true;
}

static int compare_song(const Song& left, const Song& right, const Predicate& predicate) {
    int compared = 0;
    if (predicate.sort == "id") compared = left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
    else if (predicate.sort == "title") {
        compared = left.title < right.title ? -1 : (left.title > right.title ? 1 : 0);
    } else if (predicate.sort == "bpm") compared = left.bpm < right.bpm ? -1 : (left.bpm > right.bpm ? 1 : 0);
    else if (predicate.sort == "rating") compared = left.rating < right.rating ? -1 : (left.rating > right.rating ? 1 : 0);
    else compared = left.duration < right.duration ? -1 : (left.duration > right.duration ? 1 : 0);
    if (predicate.order == "desc") compared = -compared;
    if (compared != 0) return compared;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
}

vector<string> engine::srch_filter(const Registry& registry, const Command& command) {
    Predicate predicate = parse_filter(command);
    vector<Song> songs;
    for (const Song& song : registry.all()) {
        if (matches(song, predicate)) songs.push_back(song);
    }
    sort(songs.begin(), songs.end(), [&predicate](const Song& left, const Song& right) {
        return compare_song(left, right, predicate) < 0;
    });
    if (predicate.has_limit && static_cast<i64>(songs.size()) > predicate.limit) {
        songs.resize(static_cast<size_t>(predicate.limit));
    }
    vector<string> lines = {"FILTER count=" + to_string(songs.size())};
    for (const Song& song : songs) lines.push_back("SONG " + song.row());
    return lines;
}

vector<string> engine::srch_playlist(const Registry& registry, const Command& command) {
    lex_enforce(command, {"mood", "genre", "minutes"}, {"mood", "genre", "minutes"});
    string mood = lex_text(command, "mood");
    string genre = lex_text(command, "genre");
    if (mood != "ANY" && !dom_mood(mood)) throw EngineError("BAD_ARG");
    if (genre != "ANY" && !dom_genre(genre)) throw EngineError("BAD_ARG");
    i64 minutes = lex_int(command, "minutes", 1, 600, true);
    i64 budget = minutes * 60;
    vector<Song> candidates;
    for (const Song& song : registry.all()) {
        if (mood != "ANY" && song.mood != mood) continue;
        if (genre != "ANY" && song.genre != genre) continue;
        candidates.push_back(song);
    }
    auto density = [](const Song& song) { return song.score() * 1000 / song.duration; };
    sort(candidates.begin(), candidates.end(), [&density](const Song& left, const Song& right) {
        i64 left_density = density(left);
        i64 right_density = density(right);
        if (left_density != right_density) return left_density > right_density;
        if (left.score() != right.score()) return left.score() > right.score();
        if (left.duration != right.duration) return left.duration < right.duration;
        return left.id < right.id;
    });
    vector<Song> chosen;
    i64 used = 0;
    for (const Song& song : candidates) {
        if (used + song.duration > budget) continue;
        chosen.push_back(song);
        used += song.duration;
    }
    i64 total_score = 0;
    for (const Song& song : chosen) total_score += song.score();
    vector<string> lines = {"PLAYLIST count=" + to_string(chosen.size()) +
        " total_duration=" + to_string(used) + " total_score=" + to_string(total_score)};
    for (size_t index = 0; index < chosen.size(); ++index) {
        const Song& song = chosen[index];
        lines.push_back("PICK " + to_string(index + 1) + " " + song.id + " " + song.title +
                        " " + to_string(song.duration) + " " + to_string(song.score()));
    }
    return lines;
}
