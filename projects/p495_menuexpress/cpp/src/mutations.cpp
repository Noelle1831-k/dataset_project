#include "app.hpp"

using namespace std;

string addRestaurant(State &st, History &hist, const vector<string> &args) {
  if (args.size() != 3) {
    return "ERR ARGS";
  }
  const string &rid = args[0];
  const string &name = args[1];
  long long eta = 0;
  bool etaOk = parseInteger(args[2], eta);
  if (!validId(rid)) {
    return "ERR BAD_ID";
  }
  if (!validName(name)) {
    return "ERR BAD_NAME";
  }
  if (!etaOk || eta < 0 || eta > 86400000) {
    return "ERR BAD_NUM";
  }
  if (findRest(st, rid) != nullptr) {
    return "ERR DUP_RESTAURANT";
  }
  if ((int)st.rest.size() >= MAX_REST) {
    return "ERR CAPACITY";
  }
  pushHistory(st, hist);
  Restaurant row;
  row.id = rid;
  row.name = name;
  row.eta = (int)eta;
  st.rest.push_back(row);
  return "OK RESTAURANT " + rid + " " + to_string(st.rest.size());
}

string addDish(State &st, History &hist, const vector<string> &args) {
  if (args.size() != 7) {
    return "ERR ARGS";
  }
  const string &rid = args[0];
  const string &did = args[1];
  const string &name = args[2];
  const string &tag = args[6];
  long long price = 0;
  long long prep = 0;
  long long cal = 0;
  bool priceOk = parseInteger(args[3], price);
  bool prepOk = parseInteger(args[4], prep);
  bool calOk = parseInteger(args[5], cal);
  if (!validId(rid) || !validId(did)) {
    return "ERR BAD_ID";
  }
  if (!validName(name)) {
    return "ERR BAD_NAME";
  }
  if (!priceOk || price < 1 || price > 1000000) {
    return "ERR BAD_NUM";
  }
  if (!prepOk || prep < 0 || prep > 14400000) {
    return "ERR BAD_NUM";
  }
  if (!calOk || cal < 0 || cal > 5000) {
    return "ERR BAD_NUM";
  }
  if (!validTag(tag)) {
    return "ERR BAD_TAG";
  }
  if (findRest(st, rid) == nullptr) {
    return "ERR NO_RESTAURANT";
  }
  if (findDish(st, did) != nullptr) {
    return "ERR DUP_DISH";
  }
  if ((int)st.dish.size() >= MAX_DISH) {
    return "ERR CAPACITY";
  }
  pushHistory(st, hist);
  Dish row;
  row.id = did;
  row.rid = rid;
  row.name = name;
  row.price = (int)price;
  row.prep = (int)prep;
  row.cal = (int)cal;
  row.tag = tag;
  st.dish.push_back(row);
  return "OK DISH " + did + " " + rid + " " + to_string(dishCountOf(st, rid));
}

string menuAdd(State &st, History &hist, const vector<string> &args) {
  if (args.size() != 4) {
    return "ERR ARGS";
  }
  const string &mid = args[0];
  const string &rid = args[1];
  const string &did = args[2];
  long long qty = 0;
  bool qtyOk = parseInteger(args[3], qty);
  if (!validId(mid) || !validId(rid) || !validId(did)) {
    return "ERR BAD_ID";
  }
  if (!qtyOk || qty < 1 || qty > MAX_QTY) {
    return "ERR BAD_NUM";
  }
  if (findRest(st, rid) == nullptr) {
    return "ERR NO_RESTAURANT";
  }
  Dish *dish = findDish(st, did);
  if (dish == nullptr) {
    return "ERR NO_DISH";
  }
  if (dish->rid != rid) {
    return "ERR DISH_MISMATCH";
  }
  Menu *menu = findMenu(st, mid);
  if (menu != nullptr && menu->rid != rid) {
    return "ERR MENU_CONFLICT";
  }
  if (menu == nullptr && (int)st.menu.size() >= MAX_MENU) {
    return "ERR CAPACITY";
  }
  Line *line = menu == nullptr ? nullptr : findLine(*menu, did);
  if (line == nullptr && menu != nullptr && (int)menu->lines.size() >= MAX_LINE) {
    return "ERR CAPACITY";
  }
  long long wanted = line == nullptr ? qty : (long long)line->qty + qty;
  if (wanted > MAX_QTY) {
    wanted = MAX_QTY;
  }
  pushHistory(st, hist);
  if (menu == nullptr) {
    Menu fresh;
    fresh.id = mid;
    fresh.rid = rid;
    fresh.has_sched = false;
    fresh.slot = 0;
    fresh.fee = 0;
    fresh.tax = 0;
    fresh.total = 0;
    fresh.prep = 0;
    fresh.ready = 0;
    st.menu.push_back(fresh);
    menu = &st.menu.back();
    line = nullptr;
  }
  if (line == nullptr) {
    Line row;
    row.did = did;
    row.qty = (int)wanted;
    menu->lines.push_back(row);
  } else {
    line->qty = (int)wanted;
  }
  return "OK MENU " + mid + " " + did + " " + to_string(wanted) + " " + to_string(menu->lines.size());
}

string menuDrop(State &st, History &hist, const vector<string> &args) {
  if (args.size() != 2) {
    return "ERR ARGS";
  }
  const string &mid = args[0];
  const string &did = args[1];
  if (!validId(mid) || !validId(did)) {
    return "ERR BAD_ID";
  }
  Menu *menu = findMenu(st, mid);
  if (menu == nullptr) {
    return "ERR NO_MENU";
  }
  Line *line = findLine(*menu, did);
  if (line == nullptr) {
    return "ERR NO_LINE";
  }
  pushHistory(st, hist);
  for (size_t i = 0; i < menu->lines.size(); i += 1) {
    if (menu->lines[i].did == did) {
      menu->lines.erase(menu->lines.begin() + (long)i);
      break;
    }
  }
  return "OK DROP " + mid + " " + did + " " + to_string(menu->lines.size());
}

string schedule(State &st, History &hist, const vector<string> &args) {
  if (args.size() != 3) {
    return "ERR ARGS";
  }
  const string &mid = args[0];
  const string &mode = args[1];
  long long slot = 0;
  bool slotOk = parseInteger(args[2], slot);
  if (!validId(mid)) {
    return "ERR BAD_ID";
  }
  if (!validMode(mode)) {
    return "ERR BAD_MODE";
  }
  if (!slotOk || slot < 0 || slot > 604800000) {
    return "ERR BAD_NUM";
  }
  Menu *menu = findMenu(st, mid);
  if (menu == nullptr) {
    return "ERR NO_MENU";
  }
  if (menu->lines.empty()) {
    return "ERR EMPTY_MENU";
  }
  Restaurant *rest = findRest(st, menu->rid);
  long long subtotal = menuSubtotal(st, *menu);
  long long fee = 0;
  if (mode == "delivery") {
    fee = 300 + (subtotal * 5) / 100;
    if (fee > 900) {
      fee = 900;
    }
  }
  long long tax = (subtotal * 875) / 10000;
  long long total = subtotal + fee + tax;
  int peak = 0;
  for (size_t i = 0; i < menu->lines.size(); i += 1) {
    Dish *dish = findDish(st, menu->lines[i].did);
    if (dish != nullptr && dish->prep > peak) {
      peak = dish->prep;
    }
  }
  long long prep = (long long)rest->eta + peak;
  if (mode == "delivery") {
    prep += 600;
  }
  long long ready = slot + prep;
  pushHistory(st, hist);
  menu->has_sched = true;
  menu->mode = mode;
  menu->slot = slot;
  menu->fee = fee;
  menu->tax = tax;
  menu->total = total;
  menu->prep = (int)prep;
  menu->ready = ready;
  return "OK SCHEDULE " + mid + " " + mode + " " + to_string(slot) + " " + to_string(fee)
    + " " + to_string(tax) + " " + to_string(total) + " " + to_string(prep) + " "
    + to_string(ready);
}
