#include "app.hpp"

using namespace std;

namespace app {

Totals aggregate(const vector<Room> &rooms) {
  Totals total;
  for (const Room &room : rooms) {
    total.occupancy += room.occupancy;
    total.capacity += room.capacity;
  }
  if (total.capacity > 0) {
    total.bps = (total.occupancy * 10000) / total.capacity;
  }
  return total;
}

vector<Room> zone_rooms(const Store &store, const string &zone) {
  vector<Room> picked;
  if (!valid_name(zone)) {
    return picked;
  }
  vector<Room> all = store.rooms();
  for (const Room &room : all) {
    if (room.zone == zone) {
      picked.push_back(room);
    }
  }
  sort(picked.begin(), picked.end(), [](const Room &a, const Room &b) {
    return a.id < b.id;
  });
  return picked;
}

string scope_line(const Store &store, const vector<string> &parts) {
  vector<Room> rooms = store.rooms();
  string scope = "ALL";
  if (parts.size() == 2) {
    scope = parts[1];
    rooms = zone_rooms(store, scope);
    if (rooms.empty()) {
      return ERR_NOTFOUND;
    }
  } else if (parts.size() != 1) {
    return ERR_ARG;
  }
  Totals total = aggregate(rooms);
  return "UTIL " + scope + " " + to_string(total.occupancy) + " " + to_string(total.capacity)
         + " " + to_string(total.bps);
}

string over_rooms(const Store &store, const vector<string> &parts) {
  if (parts.size() != 2) {
    return ERR_ARG;
  }
  int limit = 0;
  if (!parse_int(parts[1], 0, 10000, limit)) {
    return ERR_RANGE;
  }
  vector<Room> hits;
  vector<Room> all = store.rooms();
  for (const Room &room : all) {
    if (room.bps() >= limit) {
      hits.push_back(room);
    }
  }
  sort(hits.begin(), hits.end(), [](const Room &a, const Room &b) {
    if (a.bps() != b.bps()) {
      return a.bps() > b.bps();
    }
    return a.id < b.id;
  });
  string out = "OVER " + to_string(hits.size());
  for (const Room &room : hits) {
    out += "\n" + room.id + " " + to_string(room.bps());
  }
  return out;
}

string zone_line(const Store &store, const vector<string> &parts) {
  if (parts.size() != 2) {
    return ERR_ARG;
  }
  const string zone = parts[1];
  vector<Room> rooms = zone_rooms(store, zone);
  if (rooms.empty()) {
    return ERR_NOTFOUND;
  }
  string out = "ZONE " + zone + " " + to_string(rooms.size());
  for (const Room &room : rooms) {
    out += "\n" + room.id + " " + to_string(room.capacity) + " " + to_string(room.occupancy);
  }
  return out;
}

}  // namespace app
