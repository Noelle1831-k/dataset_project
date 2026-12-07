#include "common.hpp"

namespace engine {
using namespace std;

i64 meanOf(const vector<i64> &values) {
  if (values.empty()) {
    return 0;
  }
  i64 total = 0;
  for (i64 value : values) {
    total += value;
  }
  return total / static_cast<i64>(values.size());
}

i64 medianOf(vector<i64> values) {
  if (values.empty()) {
    return 0;
  }
  sort(values.begin(), values.end());
  const size_t middle = values.size() / 2;
  if (values.size() % 2 == 1) {
    return values[middle];
  }
  return (values[middle - 1] + values[middle]) / 2;
}

i64 percentile90(vector<i64> values) {
  if (values.empty()) {
    return 0;
  }
  sort(values.begin(), values.end());
  size_t index = (values.size() * 90) / 100;
  if (index >= values.size()) {
    index = values.size() - 1;
  }
  return values[index];
}

string formatPrediction(const Match &match) {
  return "PREDICT " + match.mid + " HOME=" + to_string(match.pHome)
      + " DRAW=" + to_string(match.pDraw) + " AWAY=" + to_string(match.pAway)
      + " PICK=" + match.pick + " CONF=" + to_string(match.confidence);
}

string formatResult(const Match &match) {
  return "RESULT " + match.mid + " OUTCOME=" + match.outcome
      + " SCORE=" + to_string(match.score) + " HIT=" + to_string(match.hit);
}

vector<string> formatReport(const Match &match) {
  vector<string> lines;
  lines.push_back("REPORT " + match.mid);
  lines.push_back("SPORT=" + match.sport + " HOME=" + match.home
                  + " AWAY=" + match.away + " STATUS=" + statusName(match.status));
  lines.push_back("FORM_HOME=" + to_string(match.formHome) + " FORM_AWAY=" + to_string(match.formAway)
                  + " ADVANTAGE=" + to_string(match.advantage) + " H2H=" + to_string(match.h2h));
  if (match.status == Status::Pending) {
    lines.push_back("PROB PENDING");
    lines.push_back("PICK=NONE CONF=0");
  } else {
    lines.push_back("PROB HOME=" + to_string(match.pHome) + " DRAW=" + to_string(match.pDraw)
                    + " AWAY=" + to_string(match.pAway));
    lines.push_back("PICK=" + match.pick + " CONF=" + to_string(match.confidence));
  }
  return lines;
}

vector<string> evaluateMetrics(const Registry &registry) {
  const Counts counts = registry.counts();
  const vector<const Match *> scored = scoredMatches(registry);
  vector<i64> probabilities;
  for (const Match *match : scored) {
    probabilities.push_back(match->pHome);
  }
  i64 hits = 0;
  vector<i64> scores;
  i64 resolved = 0;
  for (const Match &match : registry.all()) {
    if (match.status != Status::Resolved) {
      continue;
    }
    ++resolved;
    hits += match.hit;
    scores.push_back(match.score);
  }
  const i64 hitRate = resolved == 0 ? 0 : (hits * BASIS) / resolved;
  const Match *best = bestResolved(registry);
  vector<string> lines;
  lines.push_back("STATS MATCHES=" + to_string(registry.size()) + " PENDING=" + to_string(counts.pending)
                  + " PREDICTED=" + to_string(counts.predicted) + " RESOLVED=" + to_string(counts.resolved));
  lines.push_back("MEAN_HOME=" + to_string(meanOf(probabilities)) + " MEDIAN_HOME="
                  + to_string(medianOf(probabilities)) + " P90_HOME=" + to_string(percentile90(probabilities)));
  lines.push_back("HITS=" + to_string(hits) + " HIT_RATE=" + to_string(hitRate)
                  + " MEAN_SCORE=" + to_string(meanOf(scores)));
  lines.push_back("BEST=" + (best == nullptr ? string("NONE") : best->mid));
  return lines;
}

}  // namespace engine
