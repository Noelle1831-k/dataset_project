#include "app.hpp"

#include <iostream>

using namespace std;

namespace app {

string handle(Store &store, History &journal, const string &line) {
  vector<string> parts = tokenize(line);
  if (parts.empty()) {
    return "";
  }
  const string &command = parts[0];
  if (command == "ADD") {
    return add_room(store, journal, parts);
  }
  if (command == "OCC") {
    return set_occupancy(store, journal, parts);
  }
  if (command == "DEL") {
    return delete_room(store, journal, parts);
  }
  if (command == "UTIL") {
    return scope_line(store, parts);
  }
  if (command == "OVER") {
    return over_rooms(store, parts);
  }
  if (command == "ZONE") {
    return zone_line(store, parts);
  }
  if (command == "RANK") {
    return rank_line(store, parts);
  }
  if (command == "STATS") {
    if (parts.size() != 1) {
      return ERR_ARG;
    }
    return stats_line(store);
  }
  if (command == "UNDO") {
    if (parts.size() != 1) {
      return ERR_ARG;
    }
    return undo_line(journal, store);
  }
  if (command == "QUIT") {
    return QUIT_TOKEN;
  }
  return ERR_CMD;
}

}  // namespace app

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  app::Store store;
  app::History journal;
  string line;
  while (getline(cin, line)) {
    string result = app::handle(store, journal, line);
    if (result.empty()) {
      continue;
    }
    if (result == app::QUIT_TOKEN) {
      break;
    }
    cout << result << "\n";
  }
  cout.flush();
  return 0;
}
