#include "common.hpp"
#include <map>
using namespace std;
using namespace engine;

struct Scope {
    bool has_genre = false;
    bool has_mood = false;
    string genre;
    string mood;
};

static Scope read_scope(const Command& command) {
    lex_enforce(command, {"genre", "mood"});
    Scope scope;
    if (command.has("genre")) {
        scope.genre = lex_text(command, "genre");
        if (!dom_genre(scope.genre)) throw EngineError("BAD_ARG");
        scope.has_genre = true;
    }
    if (command.has("mood")) {
        scope.mood = lex_text(command, "mood");
        if (!dom_mood(scope.mood)) throw EngineError("BAD_ARG");
        scope.has_mood = true;
    }
    return scope;
}

static string top_name(const map<string, i64>& counts) {
    string best = "none";
    i64 best_count = -1;
    for (const auto& entry : counts) {
        if (entry.second > best_count ||
            (entry.second == best_count && entry.first < best)) {
            best = entry.first;
            best_count = entry.second;
        }
    }
    return best;
}

string engine::met_report(const Registry& registry, const Command& command) {
    Scope scope = read_scope(command);
    vector<Song> songs;
    for (const Song& song : registry.all()) {
        if (scope.has_genre && song.genre != scope.genre) continue;
        if (scope.has_mood && song.mood != scope.mood) continue;
        songs.push_back(song);
    }
    if (songs.empty()) throw EngineError("EMPTY");
    vector<i64> durations;
    vector<i64> ratings;
    for (const Song& song : songs) {
        durations.push_back(song.duration);
        ratings.push_back(song.rating);
    }
    sort(durations.begin(), durations.end());
    sort(ratings.begin(), ratings.end());
    size_t count = songs.size();
    i64 duration_sum = 0;
    i64 rating_sum = 0;
    for (i64 value : durations) duration_sum += value;
    for (i64 value : ratings) rating_sum += value;
    i64 mean_duration = duration_sum / static_cast<i64>(count);
    i64 avg_rating = rating_sum / static_cast<i64>(count);
    i64 median_duration = count % 2 == 1
        ? durations[count / 2]
        : (durations[count / 2 - 1] + durations[count / 2]) / 2;
    size_t p90_index = static_cast<size_t>((9 * static_cast<i64>(count) + 9) / 10 - 1);
    i64 p90_rating = ratings[p90_index];
    i64 outliers = 0;
    for (i64 value : ratings) {
        if (value > avg_rating + 15) ++outliers;
    }
    map<string, i64> genre_counts;
    map<string, i64> mood_counts;
    for (const Song& song : songs) {
        genre_counts[song.genre] += 1;
        mood_counts[song.mood] += 1;
    }
    return "REPORT count=" + to_string(count) +
        " duration=" + to_string(duration_sum) +
        " mean_duration=" + to_string(mean_duration) +
        " median_duration=" + to_string(median_duration) +
        " p90_rating=" + to_string(p90_rating) +
        " avg_rating=" + to_string(avg_rating) +
        " outliers=" + to_string(outliers) +
        " top_genre=" + top_name(genre_counts) +
        " top_mood=" + top_name(mood_counts);
}
