#include "app.hpp"

static const long long ELITE_SCORE = 800;

long long safeDen(long long value) {
  return value > 0 ? value : 1;
}

long long meanOf(long long total, long long n) {
  if (n <= 0) {
    return 0;
  }
  return total / n;
}

long long medianOf(const std::vector<long long> &scores, long long n) {
  if (n <= 0) {
    return 0;
  }
  if (n % 2 == 1) {
    return scores[static_cast<std::size_t>(n / 2)];
  }
  long long left = scores[static_cast<std::size_t>(n / 2 - 1)];
  long long right = scores[static_cast<std::size_t>(n / 2)];
  return (left + right) / 2;
}

Aggregate summarize(const std::vector<Entry> &entries) {
  Aggregate agg;
  long long n = static_cast<long long>(entries.size());
  long long totalMin = 0;
  long long totalScore = 0;
  long long best = 0;
  long long elite = 0;
  std::vector<long long> scores;
  for (std::size_t idx = 0; idx < entries.size(); ++idx) {
    const Entry &entry = entries[idx];
    totalMin += entry.minutes;
    totalScore += entry.score;
    scores.push_back(entry.score);
    if (entry.score > best) {
      best = entry.score;
    }
    if (entry.score >= ELITE_SCORE) {
      elite += 1;
    }
  }
  std::sort(scores.begin(), scores.end());
  agg.n = n;
  agg.minTotal = totalMin;
  agg.scoreTotal = totalScore;
  agg.meanScore = meanOf(totalScore, n);
  agg.medianScore = medianOf(scores, n);
  agg.bestScore = best;
  agg.elite = elite;
  agg.eff = (totalScore * 1000) / safeDen(totalMin);
  return agg;
}

std::string statsCommand(Tracker &tracker, const std::vector<std::string> &tokens) {
  std::string sport = parseWord(tokens[1], "ERR SPORT", 12, false);
  Aggregate agg = summarize(filterBySport(tracker, sport));
  return "STATS " + sport + " n=" + std::to_string(agg.n) +
         " min_total=" + std::to_string(agg.minTotal) +
         " score_total=" + std::to_string(agg.scoreTotal) +
         " mean_score=" + std::to_string(agg.meanScore) +
         " median_score=" + std::to_string(agg.medianScore) +
         " best_score=" + std::to_string(agg.bestScore) +
         " elite=" + std::to_string(agg.elite) +
         " eff=" + std::to_string(agg.eff);
}
