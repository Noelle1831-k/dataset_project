#include "app.hpp"

#include <algorithm>

int performance_score(const Match &record) {
    int goals = record.goals;
    int assists = record.assists;
    int minutes = record.minutes;
    int rating = record.rating;
    int bonus = minutes >= 90 ? 50 : minutes / 2;
    return goals * 300 + assists * 180 + rating * 4 + bonus;
}

std::vector<RankedMatch> rank_matches(const std::vector<Match> &matches, int limit) {
    std::vector<RankedMatch> ranked;
    ranked.reserve(matches.size());
    for (std::size_t index = 0; index < matches.size(); ++index) {
        RankedMatch item;
        item.record = matches[index];
        item.score = performance_score(matches[index]);
        ranked.push_back(item);
    }
    std::sort(ranked.begin(), ranked.end(),
              [](const RankedMatch &left, const RankedMatch &right) {
                  if (left.score != right.score) {
                      return left.score > right.score;
                  }
                  return left.record.id < right.record.id;
              });
    if (limit < static_cast<int>(ranked.size())) {
        ranked.resize(static_cast<std::size_t>(limit));
    }
    return ranked;
}

BestMatch best_match(const std::vector<Match> &matches) {
    BestMatch best;
    best.best_id = "-";
    for (std::size_t index = 0; index < matches.size(); ++index) {
        int score = performance_score(matches[index]);
        if (!best.found || score > best.score) {
            best.found = true;
            best.record = matches[index];
            best.score = score;
        } else if (score == best.score && matches[index].id < best.record.id) {
            best.record = matches[index];
        }
    }
    if (best.found) {
        best.best_id = best.record.id;
    }
    return best;
}
