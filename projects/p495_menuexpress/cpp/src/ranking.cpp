#include "app.hpp"

#include <algorithm>

using namespace std;

namespace {

bool rankLess(const RankRow &left, const RankRow &right) {
  if (left.score != right.score) {
    return left.score > right.score;
  }
  if (left.n != right.n) {
    return left.n > right.n;
  }
  return left.rid < right.rid;
}

}  // namespace

vector<RankRow> scoreRows(State &st, const string &tag) {
  vector<RankRow> rows;
  for (size_t i = 0; i < st.rest.size(); i += 1) {
    Restaurant &rest = st.rest[i];
    vector<Dish *> picked = dishesWithTag(st, rest.id, tag);
    if (picked.empty()) {
      continue;
    }
    long long priceSum = 0;
    long long calSum = 0;
    long long minPrep = -1;
    for (size_t j = 0; j < picked.size(); j += 1) {
      priceSum += picked[j]->price;
      calSum += picked[j]->cal;
      if (minPrep < 0 || picked[j]->prep < minPrep) {
        minPrep = picked[j]->prep;
      }
    }
    if (minPrep < 0) {
      minPrep = 0;
    }
    long long count = (long long)picked.size();
    RankRow row;
    row.rid = rest.id;
    row.score = (priceSum * 100) / count + calSum / count - minPrep / 10;
    row.n = (int)count;
    row.avg = priceSum / count;
    rows.push_back(row);
  }
  sort(rows.begin(), rows.end(), rankLess);
  return rows;
}

string rankCommand(State &st, History &, const vector<string> &args) {
  if (args.size() != 2) {
    return "ERR ARGS";
  }
  long long k = 0;
  bool kOk = parseInteger(args[0], k);
  const string &tag = args[1];
  if (!kOk || k < 1 || k > 50) {
    return "ERR BAD_NUM";
  }
  if (!validTag(tag)) {
    return "ERR BAD_TAG";
  }
  vector<RankRow> rows = scoreRows(st, tag);
  if (rows.empty()) {
    return "ERR NO_MATCH";
  }
  size_t limit = (size_t)k;
  if (limit > rows.size()) {
    limit = rows.size();
  }
  string out = "";
  for (size_t pos = 0; pos < limit; pos += 1) {
    const RankRow &row = rows[pos];
    if (pos > 0) {
      out += "\n";
    }
    out += "RANK " + to_string(pos + 1) + " " + row.rid + " " + to_string(row.score)
      + " " + to_string(row.n) + " " + to_string(row.avg);
  }
  return out;
}

bool topRestaurant(State &st, string &rid, int &count) {
  bool found = false;
  for (size_t i = 0; i < st.rest.size(); i += 1) {
    Restaurant &rest = st.rest[i];
    int held = (int)dishesOfRest(st, rest.id).size();
    if (held == 0) {
      continue;
    }
    if (!found || held > count || (held == count && rest.id < rid)) {
      rid = rest.id;
      count = held;
      found = true;
    }
  }
  return found;
}
