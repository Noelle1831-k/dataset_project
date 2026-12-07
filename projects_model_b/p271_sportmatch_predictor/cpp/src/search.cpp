#include "common.hpp"

namespace engine {
using namespace std;

namespace {

bool byProbability(const Match *left, const Match *right) {
  if (left->pHome != right->pHome) {
    return left->pHome > right->pHome;
  }
  return left->mid < right->mid;
}

bool byScore(const Match *left, const Match *right) {
  if (left->score != right->score) {
    return left->score > right->score;
  }
  return left->mid < right->mid;
}

}  // namespace

vector<const Match *> scoredMatches(const Registry &registry) {
  vector<const Match *> rows;
  for (const Match &match : registry.all()) {
    if (match.status != Status::Pending) {
      rows.push_back(&match);
    }
  }
  return rows;
}

vector<const Match *> filterMatches(const Registry &registry, const string &sport, i64 minimum) {
  vector<const Match *> rows;
  for (const Match *match : scoredMatches(registry)) {
    if (match->sport != sport) {
      continue;
    }
    if (match->pHome < minimum) {
      continue;
    }
    rows.push_back(match);
  }
  sort(rows.begin(), rows.end(), byProbability);
  return rows;
}

vector<const Match *> leaderboard(const Registry &registry, i64 limit) {
  vector<const Match *> rows;
  for (const Match &match : registry.all()) {
    if (match.status != Status::Resolved) {
      continue;
    }
    rows.push_back(&match);
  }
  sort(rows.begin(), rows.end(), byScore);
  if (rows.size() > static_cast<size_t>(limit)) {
    rows.resize(static_cast<size_t>(limit));
  }
  return rows;
}

const Match *bestResolved(const Registry &registry) {
  const Match *best = nullptr;
  for (const Match &match : registry.all()) {
    if (match.status != Status::Resolved) {
      continue;
    }
    if (best == nullptr || match.score > best->score) {
      best = &match;
    } else if (match.score == best->score && match.mid < best->mid) {
      best = &match;
    }
  }
  return best;
}

}  // namespace engine
