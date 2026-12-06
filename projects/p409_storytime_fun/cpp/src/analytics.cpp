#include "app.hpp"

long long word_median(const std::vector<long long> &words) {
    long long count = static_cast<long long>(words.size());
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return words[static_cast<size_t>(count / 2)];
    }
    long long left = words[static_cast<size_t>(count / 2 - 1)];
    long long right = words[static_cast<size_t>(count / 2)];
    return (left + right) / 2;
}

std::string stats_line(const Story &story) {
    std::vector<long long> words = scene_words(story);
    std::sort(words.begin(), words.end());
    long long count = static_cast<long long>(words.size());
    long long total = total_words(story);
    long long mean = count > 0 ? total / count : 0;
    long long median = word_median(words);
    long long low = count > 0 ? words[0] : 0;
    long long high = count > 0 ? words[static_cast<size_t>(count - 1)] : 0;
    long long quiz = quiz_points(story);
    long long score = readiness(story);
    return "STATS " + story.id + " " + std::to_string(count) + " " + std::to_string(total) + " " +
        std::to_string(mean) + " " + std::to_string(median) + " " + std::to_string(low) + " " +
        std::to_string(high) + " " + std::to_string(quiz) + " " + std::to_string(score);
}
