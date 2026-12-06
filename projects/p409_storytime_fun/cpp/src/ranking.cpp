#include "app.hpp"

long long readiness(const Story &story) {
    long long words = total_words(story);
    long long themes = theme_points(story);
    long long chars = 0;
    for (size_t i = 0; i < story.scenes.size(); ++i) {
        long long weight = 0;
        if (char_weight(story.scenes[i].character, weight)) {
            chars += weight;
        }
    }
    long long quiz = quiz_points(story);
    long long span = story.age_max - story.age_min;
    long long raw = words / 20 + themes * 2 + chars * 3 + quiz * 2 + span * 2;
    if (raw > 100) {
        return 100;
    }
    return raw;
}

std::vector<RankRow> rank_stories(const State &state, long long limit) {
    std::vector<RankRow> rows;
    std::map<std::string, Story>::const_iterator it = state.stories.begin();
    while (it != state.stories.end()) {
        const Story &story = it->second;
        RankRow row;
        row.id = story.id;
        row.score = readiness(story);
        row.words = total_words(story);
        rows.push_back(row);
        ++it;
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &a, const RankRow &b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        if (a.words != b.words) {
            return a.words > b.words;
        }
        return a.id < b.id;
    });
    if (static_cast<long long>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}
