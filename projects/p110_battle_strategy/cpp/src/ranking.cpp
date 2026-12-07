#include "app.hpp"

using namespace std;

static bool rankLess(const Unit &left, const Unit &right) {
  if (left.power != right.power) {
    return left.power > right.power;
  }
  if (left.sector != right.sector) {
    return left.sector < right.sector;
  }
  return left.id < right.id;
}

vector<string> rankCommand(const World &world, const vector<string> &tokens) {
  if (tokens.size() != 2) {
    return {"ERR ARGS"};
  }
  int limit = 0;
  if (!parsePositive(tokens[1], &limit)) {
    return {"ERR ARGS"};
  }
  vector<Unit> rows;
  for (const Unit &unit : world.units) {
    if (unit.status == ACTIVE) {
      rows.push_back(unit);
    }
  }
  sort(rows.begin(), rows.end(), rankLess);
  if (limit > (int)rows.size()) {
    limit = (int)rows.size();
  }
  vector<string> out;
  out.push_back("RANK " + to_string(limit));
  int pos = 1;
  for (int i = 0; i < limit; i += 1) {
    const Unit &unit = rows[i];
    out.push_back("R " + to_string(pos) + " " + to_string(unit.id) + " " +
                  unit.name + " " + to_string(unit.power));
    pos += 1;
  }
  return out;
}
