#include "app.hpp"

using namespace std;

namespace app {

int median_occupancy(const vector<Room> &rooms) {
  if (rooms.empty()) {
    return 0;
  }
  vector<int> values;
  values.reserve(rooms.size());
  for (const Room &room : rooms) {
    values.push_back(room.occupancy);
  }
  sort(values.begin(), values.end());
  int slot = (static_cast<int>(values.size()) - 1) / 2;
  return values[slot];
}

int hot_count(const vector<Room> &rooms) {
  int hot = 0;
  for (const Room &room : rooms) {
    if (room.bps() >= HOT_BPS) {
      hot += 1;
    }
  }
  return hot;
}

int total_area(const vector<Room> &rooms) {
  int area = 0;
  for (const Room &room : rooms) {
    area += room.area;
  }
  return area;
}

string stats_line(const Store &store) {
  vector<Room> rooms = store.rooms();
  Totals total = aggregate(rooms);
  int area = total_area(rooms);
  int count = static_cast<int>(rooms.size());
  int mean = 0;
  if (count > 0) {
    mean = (total.occupancy * 10000) / count;
  }
  int median = median_occupancy(rooms);
  int hot = hot_count(rooms);
  int idle = total.capacity - total.occupancy;
  return "STATS rooms=" + to_string(count) + " cap=" + to_string(total.capacity)
         + " occ=" + to_string(total.occupancy) + " area=" + to_string(area)
         + " util=" + to_string(total.bps) + " mean_occ=" + to_string(mean)
         + " median_occ=" + to_string(median) + " hot=" + to_string(hot)
         + " idle=" + to_string(idle);
}

}  // namespace app
