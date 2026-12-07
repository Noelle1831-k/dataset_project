#include "app.hpp"

using namespace std;

namespace app {

string rank_line(const Store &store, const vector<string> &parts) {
  if (parts.size() != 2) {
    return ERR_ARG;
  }
  int limit = 0;
  if (!parse_int(parts[1], 1, 1000, limit)) {
    return ERR_RANGE;
  }
  vector<Room> ordered = store.rooms();
  sort(ordered.begin(), ordered.end(), [](const Room &a, const Room &b) {
    if (a.bps() != b.bps()) {
      return a.bps() > b.bps();
    }
    return a.id < b.id;
  });
  int shown = static_cast<int>(ordered.size());
  if (limit < shown) {
    shown = limit;
  }
  string out = "RANK " + to_string(shown);
  for (int i = 0; i < shown; ++i) {
    out += "\n" + to_string(i + 1) + " " + ordered[i].id + " " + ordered[i].zone + " "
           + to_string(ordered[i].bps());
  }
  return out;
}

}  // namespace app
