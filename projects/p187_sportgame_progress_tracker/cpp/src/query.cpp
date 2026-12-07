#include "app.hpp"

std::vector<Entry> filterBySport(Tracker &tracker, const std::string &sport) {
  std::vector<Entry> out;
  for (std::map<long long, Entry>::const_iterator it = tracker.entries.begin();
       it != tracker.entries.end(); ++it) {
    if (it->second.sport == sport) {
      out.push_back(it->second);
    }
  }
  return out;
}

std::vector<Entry> filterByGame(Tracker &tracker, const std::string &sport,
                                const std::string &game) {
  std::vector<Entry> out;
  for (std::map<long long, Entry>::const_iterator it = tracker.entries.begin();
       it != tracker.entries.end(); ++it) {
    if (it->second.sport != sport) {
      continue;
    }
    if (it->second.game != game) {
      continue;
    }
    out.push_back(it->second);
  }
  return out;
}

std::vector<Entry> filterByScore(Tracker &tracker, const std::string &sport,
                                 long long floorScore) {
  std::vector<Entry> out;
  for (std::map<long long, Entry>::const_iterator it = tracker.entries.begin();
       it != tracker.entries.end(); ++it) {
    if (it->second.sport == sport && it->second.score >= floorScore) {
      out.push_back(it->second);
    }
  }
  return out;
}

std::vector<Entry> selectGame(Tracker &tracker, const std::string &sport,
                              const std::string &game, bool hasGame) {
  if (!hasGame) {
    return filterBySport(tracker, sport);
  }
  return filterByGame(tracker, sport, game);
}

std::size_t countBySport(Tracker &tracker, const std::string &sport) {
  return filterBySport(tracker, sport).size();
}

std::vector<std::string> distinctGames(Tracker &tracker, const std::string &sport) {
  std::map<std::string, bool> games;
  for (std::map<long long, Entry>::const_iterator it = tracker.entries.begin();
       it != tracker.entries.end(); ++it) {
    if (it->second.sport == sport) {
      games[it->second.game] = true;
    }
  }
  std::vector<std::string> names;
  for (std::map<std::string, bool>::const_iterator it = games.begin();
       it != games.end(); ++it) {
    names.push_back(it->first);
  }
  return names;
}
