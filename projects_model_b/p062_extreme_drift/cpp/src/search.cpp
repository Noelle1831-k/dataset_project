#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool rank_less(const DriftDriver &left, const DriftDriver &right) {
  if (left.total != right.total) {
    return left.total > right.total;
  }
  if (left.best != right.best) {
    return left.best > right.best;
  }
  return left.id < right.id;
}

}  // namespace

bool engine::is_filter_class(const string &value) {
  return value == "ALL" || is_class(value);
}

vector<string> engine::filter_drivers(const vector<DriftDriver> &drivers, i64 min_total,
                                      const string &car_class) {
  vector<DriftDriver> rows;
  for (const DriftDriver &driver : drivers) {
    if (driver.total < min_total) {
      continue;
    }
    if (car_class != "ALL" && driver.car_class != car_class) {
      continue;
    }
    rows.push_back(driver);
  }
  sort(rows.begin(), rows.end(), rank_less);
  vector<string> lines;
  lines.push_back("FILTER count=" + to_string(rows.size()));
  for (const DriftDriver &driver : rows) {
    lines.push_back("ROW id=" + driver.id + " total=" + to_string(driver.total) +
                    " best=" + to_string(driver.best) + " class=" + driver.car_class);
  }
  return lines;
}

vector<string> engine::leaderboard(const vector<DriftDriver> &drivers, i64 top_k) {
  vector<DriftDriver> rows = drivers;
  sort(rows.begin(), rows.end(), rank_less);
  if (static_cast<i64>(rows.size()) > top_k) {
    rows.resize(static_cast<size_t>(top_k));
  }
  vector<string> lines;
  lines.push_back("LEADERBOARD count=" + to_string(rows.size()));
  for (size_t index = 0; index < rows.size(); index += 1) {
    const DriftDriver &driver = rows[index];
    lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + driver.id +
                    " total=" + to_string(driver.total) + " best=" + to_string(driver.best));
  }
  return lines;
}

i64 engine::count_below(const vector<DriftDriver> &drivers, i64 threshold) {
  i64 count = 0;
  for (const DriftDriver &driver : drivers) {
    if (driver.runs > 0 && driver.total < threshold) {
      count += 1;
    }
  }
  return count;
}
