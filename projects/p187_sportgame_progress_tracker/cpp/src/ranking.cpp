#include "app.hpp"

long long compositeOf(const Entry &entry) {
  long long den = entry.minutes > 0 ? entry.minutes : 1;
  long long pace = (entry.score * 600) / den;
  return entry.score * 100 + entry.stat * 10 + pace;
}

bool compareEntries(const Entry &left, const Entry &right) {
  long long leftComp = compositeOf(left);
  long long rightComp = compositeOf(right);
  if (leftComp != rightComp) {
    return leftComp > rightComp;
  }
  if (left.minutes != right.minutes) {
    return left.minutes < right.minutes;
  }
  return left.sid < right.sid;
}

std::vector<Entry> sortCandidates(const std::vector<Entry> &candidates) {
  std::vector<Entry> ordered = candidates;
  std::sort(ordered.begin(), ordered.end(), compareEntries);
  return ordered;
}

std::vector<std::string> rankCommand(Tracker &tracker,
                                     const std::vector<std::string> &tokens) {
  std::string sport = parseWord(tokens[1], "ERR SPORT", 12, false);
  bool hasGame = false;
  std::string game;
  long long rankK = 0;
  if (tokens.size() == 3) {
    rankK = parseBounded(tokens[2], MIN_RANK, MAX_RANK);
  } else if (tokens.size() == 4) {
    game = parseWord(tokens[2], "ERR GAME", 12, true);
    hasGame = true;
    rankK = parseBounded(tokens[3], MIN_RANK, MAX_RANK);
  } else {
    throw CommandError("ERR SYNTAX");
  }

  std::vector<Entry> candidates = selectGame(tracker, sport, game, hasGame);
  std::vector<Entry> ordered = sortCandidates(candidates);
  long long available = static_cast<long long>(ordered.size());
  long long shown = rankK > available ? available : rankK;
  std::string label = hasGame ? game : "*";

  std::vector<std::string> lines;
  lines.push_back("RANK " + sport + " " + label + " k=" + std::to_string(rankK) +
                  " n=" + std::to_string(shown));
  long long pos = 0;
  while (pos < shown) {
    const Entry &entry = ordered[static_cast<std::size_t>(pos)];
    lines.push_back(std::to_string(pos + 1) + " " + std::to_string(entry.sid) +
                    " " + entry.game + " " + std::to_string(compositeOf(entry)));
    pos += 1;
  }
  return lines;
}
