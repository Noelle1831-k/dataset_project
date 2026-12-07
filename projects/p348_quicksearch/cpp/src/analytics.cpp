#include "app.hpp"

#include <algorithm>
#include <map>
#include <utility>

std::string topAuthor(const Store &state) {
    std::map<std::string, std::pair<int, int> > totals;
    for (std::size_t i = 0; i < state.books.size(); ++i) {
        const Book &book = state.books[i];
        if (totals.find(book.author) == totals.end()) {
            totals[book.author] = std::make_pair(0, 0);
        }
        totals[book.author].first += 1;
        totals[book.author].second += book.score;
    }
    std::string bestAuthor;
    int bestCount = 0;
    int bestScore = 0;
    bool hasBest = false;
    for (std::map<std::string, std::pair<int, int> >::const_iterator it = totals.begin();
         it != totals.end(); ++it) {
        int count = it->second.first;
        int score = it->second.second;
        if (!hasBest || count > bestCount || (count == bestCount && score > bestScore) ||
            (count == bestCount && score == bestScore && it->first < bestAuthor)) {
            bestAuthor = it->first;
            bestCount = count;
            bestScore = score;
            hasBest = true;
        }
    }
    return hasBest ? bestAuthor : "-";
}

std::string formatStats(const Store &state) {
    int count = static_cast<int>(state.books.size());
    int reading = static_cast<int>(state.reading.size());
    int total = 0;
    std::vector<int> scores;
    for (std::size_t i = 0; i < state.books.size(); ++i) {
        total += state.books[i].score;
        scores.push_back(state.books[i].score);
    }
    int mean = count > 0 ? total / count : 0;
    std::sort(scores.begin(), scores.end());
    int median = count > 0 ? scores[static_cast<std::size_t>((count - 1) / 2)] : 0;
    std::string author = topAuthor(state);
    return "STATS books=" + std::to_string(count) +
           " reading=" + std::to_string(reading) +
           " total_score=" + std::to_string(total) +
           " mean_score=" + std::to_string(mean) +
           " median_score=" + std::to_string(median) +
           " top_author=" + author;
}
