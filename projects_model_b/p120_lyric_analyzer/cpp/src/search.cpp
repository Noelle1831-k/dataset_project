#include "common.hpp"
namespace engine {
using namespace std;

vector<string> Searcher::filter(const FieldMap& fields) {
    rejectUnknown(fields, {"genre", "theme", "min_words", "max_words"});
    string genre = fields.has("genre") ? allowedArg(fields, "genre", GENRES, false) : "";
    string theme = fields.has("theme") ? allowedArg(fields, "theme", THEMES, false) : "";
    i64 minimum = intArg(fields, "min_words", 0, 1000, false, -1);
    i64 maximum = intArg(fields, "max_words", 0, 1000, false, -1);
    if (minimum >= 0 && maximum >= 0 && minimum > maximum) throw Error(Status::BadArg);
    vector<const Song*> picked;
    for (const Song* song : registry.ordered()) {
        i64 words = static_cast<i64>(songWords(*song).size());
        if (!genre.empty() && song->genre != genre) continue;
        if (!theme.empty() && song->theme != theme) continue;
        if (minimum >= 0 && words < minimum) continue;
        if (maximum >= 0 && words > maximum) continue;
        picked.push_back(song);
    }
    vector<string> lines = {"OK FILTER count=" + to_string(picked.size())};
    for (const Song* song : picked) lines.push_back(renderSong(*song));
    return lines;
}

vector<string> Searcher::leaderboard(const FieldMap& fields) {
    rejectUnknown(fields, {"by", "top"});
    string by = allowedArg(fields, "by", {"words", "tone", "rhyme", "repeat", "score"});
    i64 top = intArg(fields, "top", 1, 20);
    struct Row { string id; i64 value; };
    vector<Row> rows;
    for (const Song* song : registry.ordered()) {
        Stats stats = calculateSong(*song);
        rows.push_back({song->sid, metricValue(stats, by)});
    }
    if (rows.empty()) throw Error(Status::Empty);
    sort(rows.begin(), rows.end(), [](const Row& left, const Row& right) {
        if (left.value != right.value) return left.value > right.value;
        return left.id < right.id;
    });
    size_t visible = min(static_cast<size_t>(top), rows.size());
    vector<string> lines = {"OK LEADERBOARD by=" + by + " count=" + to_string(visible)};
    for (size_t index = 0; index < visible; ++index) {
        lines.push_back("RANK pos=" + to_string(index + 1) + " id=" + rows[index].id +
                        " value=" + to_string(rows[index].value));
    }
    return lines;
}

} // namespace engine
