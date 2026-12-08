#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

static bool byId(const Facility &left, const Facility &right) { return left.fid < right.fid; }

vector<Facility> select(const vector<Facility> &items, const string &kind, const string &sortKey, i64 limit) {
  vector<Facility> rows;
  for (const Facility &item : items) if (kind == "all" || item.kind == kind) rows.push_back(item);
  if (sortKey == "id") {
    sort(rows.begin(), rows.end(), byId);
  } else {
    sort(rows.begin(), rows.end(), [&sortKey](const Facility &left, const Facility &right) {
      i64 a = sortKey == "appeal" ? left.appeal : sortKey == "capacity" ? left.capacity : left.cost;
      i64 b = sortKey == "appeal" ? right.appeal : sortKey == "capacity" ? right.capacity : right.cost;
      if (a != b) return a > b;
      return left.fid < right.fid;
    });
  }
  if (limit < static_cast<i64>(rows.size())) rows.resize(static_cast<size_t>(limit));
  return rows;
}

vector<string> renderTop(const vector<Facility> &rows) {
  vector<string> lines{"TOP n=" + to_string(rows.size())};
  for (size_t pos = 0; pos < rows.size(); ++pos) {
    const Facility &item = rows[pos];
    lines.push_back("FACILITY rank=" + to_string(pos + 1) + " id=" + item.fid + " kind=" + item.kind + " appeal=" + to_string(item.appeal) + " capacity=" + to_string(item.capacity) + " cost=" + to_string(item.cost));
  }
  return lines;
}

bool validKind(const string &kind) {
  return kind == "all" || kind == "hotel" || kind == "restaurant" || kind == "sport" || kind == "spa";
}

bool validSort(const string &sortKey) {
  return sortKey == "appeal" || sortKey == "capacity" || sortKey == "cost" || sortKey == "id";
}
}
