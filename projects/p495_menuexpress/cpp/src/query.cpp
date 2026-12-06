#include "app.hpp"

#include <algorithm>

using namespace std;

namespace {

struct Row {
  string did;
  string name;
  int qty;
  int price;
  long long total;
};

bool rowLess(const Row &left, const Row &right) {
  if (left.price != right.price) {
    return left.price > right.price;
  }
  return left.did < right.did;
}

}  // namespace

vector<Dish *> dishesOfRest(State &st, const string &rid) {
  vector<Dish *> picked;
  for (size_t i = 0; i < st.dish.size(); i += 1) {
    if (st.dish[i].rid == rid) {
      picked.push_back(&st.dish[i]);
    }
  }
  return picked;
}

vector<Dish *> dishesWithTag(State &st, const string &rid, const string &tag) {
  vector<Dish *> picked;
  for (size_t i = 0; i < st.dish.size(); i += 1) {
    Dish &dish = st.dish[i];
    if (dish.rid == rid && dish.tag == tag) {
      picked.push_back(&dish);
    }
  }
  return picked;
}

string renderMenu(State &st, Menu &menu) {
  vector<Row> rows;
  for (size_t i = 0; i < menu.lines.size(); i += 1) {
    Dish *dish = findDish(st, menu.lines[i].did);
    if (dish == nullptr) {
      continue;
    }
    Row row;
    row.did = menu.lines[i].did;
    row.name = dish->name;
    row.qty = menu.lines[i].qty;
    row.price = dish->price;
    row.total = (long long)dish->price * menu.lines[i].qty;
    rows.push_back(row);
  }
  sort(rows.begin(), rows.end(), rowLess);
  string out = "";
  int items = 0;
  long long subtotal = 0;
  for (size_t i = 0; i < rows.size(); i += 1) {
    const Row &row = rows[i];
    out += "ITEM " + row.did + " " + row.name + " " + to_string(row.qty) + " "
      + to_string(row.price) + " " + to_string(row.total) + "\n";
    items += row.qty;
    subtotal += row.total;
  }
  out += "TOTAL " + menu.id + " " + menu.rid + " " + to_string(rows.size()) + " "
    + to_string(items) + " " + to_string(subtotal);
  return out;
}

string menuShowCommand(State &st, History &, const vector<string> &args) {
  if (args.size() != 1) {
    return "ERR ARGS";
  }
  const string &mid = args[0];
  if (!validId(mid)) {
    return "ERR BAD_ID";
  }
  Menu *menu = findMenu(st, mid);
  if (menu == nullptr) {
    return "ERR NO_MENU";
  }
  return renderMenu(st, *menu);
}
