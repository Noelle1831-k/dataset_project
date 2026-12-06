#include "app.hpp"

#include <map>

using namespace std;

namespace {

struct Totals {
  long long rest;
  long long dish;
  long long menu;
  long long lines;
  long long items;
  long long subtotal;
};

Totals collectTotals(State &st) {
  Totals out;
  out.rest = (long long)st.rest.size();
  out.dish = (long long)st.dish.size();
  out.menu = (long long)st.menu.size();
  out.lines = 0;
  out.items = 0;
  out.subtotal = 0;
  for (size_t i = 0; i < st.menu.size(); i += 1) {
    Menu &menu = st.menu[i];
    out.lines += (long long)menu.lines.size();
    out.items += menuItems(menu);
    out.subtotal += menuSubtotal(st, menu);
  }
  return out;
}

bool tagStats(State &st, string &tag, long long &count, long long &avg) {
  map<string, int> counts;
  map<string, long long> sums;
  for (size_t i = 0; i < st.dish.size(); i += 1) {
    Dish &dish = st.dish[i];
    counts[dish.tag] += 1;
    sums[dish.tag] += dish.price;
  }
  if (counts.empty()) {
    return false;
  }
  string best = "";
  for (map<string, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
    if (best.empty()) {
      best = it->first;
    } else if (it->second > counts[best]) {
      best = it->first;
    } else if (it->second == counts[best] && it->first < best) {
      best = it->first;
    }
  }
  tag = best;
  count = (long long)counts[best];
  avg = sums[best] / count;
  return true;
}

}  // namespace

string statsCommand(State &st, History &, const vector<string> &args) {
  if (args.size() != 0) {
    return "ERR ARGS";
  }
  Totals row = collectTotals(st);
  string out = "STATS " + to_string(row.rest) + " " + to_string(row.dish) + " "
    + to_string(row.menu) + " " + to_string(row.lines) + " " + to_string(row.items)
    + " " + to_string(row.subtotal);
  string rid = "";
  int topCount = 0;
  if (topRestaurant(st, rid, topCount)) {
    out += "\nTOP " + rid + " " + to_string(topCount);
  } else {
    out += "\nTOP - 0";
  }
  string tag = "";
  long long count = 0;
  long long avg = 0;
  if (tagStats(st, tag, count, avg)) {
    out += "\nTAG " + tag + " " + to_string(count) + " " + to_string(avg);
  } else {
    out += "\nTAG - 0 0";
  }
  return out;
}
