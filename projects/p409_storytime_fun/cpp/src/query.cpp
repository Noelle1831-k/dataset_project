#include "app.hpp"

std::vector<long long> scene_words(const Story &story) {
    std::vector<long long> words;
    for (size_t i = 0; i < story.scenes.size(); ++i) {
        words.push_back(story.scenes[i].words);
    }
    return words;
}

long long total_words(const Story &story) {
    long long total = 0;
    for (size_t i = 0; i < story.scenes.size(); ++i) {
        total += story.scenes[i].words;
    }
    return total;
}

long long quiz_points(const Story &story) {
    long long points = 0;
    for (size_t i = 0; i < story.scenes.size(); ++i) {
        points += story.scenes[i].qcount * story.scenes[i].difficulty;
    }
    return points;
}

long long theme_points(const Story &story) {
    long long points = 0;
    for (size_t i = 0; i < story.scenes.size(); ++i) {
        long long weight = 0;
        if (theme_weight(story.scenes[i].theme, weight)) {
            points += weight;
        }
    }
    return points;
}

std::vector<FindRow> find_scenes(const State &state, const std::string &theme, long long min_words) {
    std::vector<FindRow> matches;
    std::map<std::string, Story>::const_iterator it = state.stories.begin();
    while (it != state.stories.end()) {
        const Story &story = it->second;
        for (size_t j = 0; j < story.scenes.size(); ++j) {
            const Scene &scene = story.scenes[j];
            if (scene.theme == theme && scene.words >= min_words) {
                FindRow row;
                row.story = story.id;
                row.scene = scene.id;
                row.words = scene.words;
                matches.push_back(row);
            }
        }
        ++it;
    }
    std::sort(matches.begin(), matches.end(), [](const FindRow &a, const FindRow &b) {
        if (a.words != b.words) {
            return a.words > b.words;
        }
        if (a.story != b.story) {
            return a.story < b.story;
        }
        return a.scene < b.scene;
    });
    return matches;
}
