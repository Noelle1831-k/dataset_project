#include "app.hpp"

using namespace std;

static bool byIdLess(const Unit &left, const Unit &right) {
  return left.id < right.id;
}

static bool byPowerLess(const Unit &left, const Unit &right) {
  if (left.power != right.power) {
    return left.power > right.power;
  }
  return left.id < right.id;
}

static vector<string> rowsToLines(const string &header, const vector<Unit> &rows) {
  vector<string> out;
  out.push_back(header);
  for (const Unit &unit : rows) {
    out.push_back("Q " + to_string(unit.id) + " " + unit.name + " " + to_string(unit.power));
  }
  return out;
}

static string lowerText(const string &text) {
  string out = text;
  for (size_t i = 0; i < out.size(); i += 1) {
    out[i] = (char)tolower((unsigned char)out[i]);
  }
  return out;
}

vector<string> queryCommand(const World &world, const vector<string> &tokens) {
  if (tokens.size() < 2 || tokens.size() > 3) {
    return {"ERR ARGS"};
  }
  string mode = lowerText(tokens[1]);
  if (mode == "sector") {
    if (tokens.size() != 3) {
      return {"ERR ARGS"};
    }
    int sector = 0;
    if (!parsePositive(tokens[2], &sector) || sector > world.sectors) {
      return {"ERR SECTOR"};
    }
    vector<Unit> rows;
    for (const Unit &unit : world.units) {
      if (unit.status == ACTIVE && unit.sector == sector) {
        rows.push_back(unit);
      }
    }
    sort(rows.begin(), rows.end(), byPowerLess);
    return rowsToLines("QUERY sector " + to_string(sector) + " " + to_string(rows.size()), rows);
  }
  if (mode == "name") {
    if (tokens.size() != 3) {
      return {"ERR ARGS"};
    }
    string prefix = tokens[2];
    vector<Unit> rows;
    for (const Unit &unit : world.units) {
      if (prefix.empty() || unit.name.compare(0, prefix.size(), prefix) == 0) {
        rows.push_back(unit);
      }
    }
    sort(rows.begin(), rows.end(), byIdLess);
    return rowsToLines("QUERY name " + prefix + " " + to_string(rows.size()), rows);
  }
  if (mode == "status") {
    if (tokens.size() != 3) {
      return {"ERR ARGS"};
    }
    string label = tokens[2];
    for (size_t i = 0; i < label.size(); i += 1) {
      label[i] = (char)toupper((unsigned char)label[i]);
    }
    int status = -1;
    if (label == "ACTIVE") {
      status = ACTIVE;
    } else if (label == "DEFEATED") {
      status = DEFEATED;
    } else {
      return {"ERR ARGS"};
    }
    vector<Unit> rows;
    for (const Unit &unit : world.units) {
      if (unit.status == status) {
        rows.push_back(unit);
      }
    }
    sort(rows.begin(), rows.end(), byIdLess);
    return rowsToLines("QUERY status " + label + " " + to_string(rows.size()), rows);
  }
  return {"ERR QUERY"};
}
