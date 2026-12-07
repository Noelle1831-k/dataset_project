#include "common.hpp"

using namespace std;
using namespace engine;

Account engine::make_account(const string &id, const string &name, const string &type,
                             i64 open) {
  Account account;
  account.id = id;
  account.name = name;
  account.type = type;
  account.open = open;
  return account;
}

Budget engine::make_budget(const string &cat, i64 limit) {
  Budget budget;
  budget.cat = cat;
  budget.limit = limit;
  return budget;
}

Entry engine::make_entry(const string &id, const string &acct, const string &kind,
                         const string &cat, i64 amt, i64 day) {
  Entry entry;
  entry.id = id;
  entry.acct = acct;
  entry.kind = kind;
  entry.cat = cat;
  entry.amt = amt;
  entry.day = day;
  return entry;
}

Goal engine::make_goal(const string &id, const string &name, i64 target, i64 by) {
  Goal goal;
  goal.id = id;
  goal.name = name;
  goal.target = target;
  goal.by = by;
  goal.funded = 0;
  return goal;
}

string engine::goal_status(const Goal &goal) {
  return goal.funded >= goal.target ? "MET" : "OPEN";
}

i64 engine::util_bp(i64 part, i64 whole) {
  if (whole <= 0) {
    return 0;
  }
  return part * 10000 / whole;
}

i64 engine::signed_bp(i64 value, i64 base) {
  if (base <= 0) {
    return 0;
  }
  i64 magnitude = (value < 0 ? -value : value) * 10000 / base;
  return value < 0 ? -magnitude : magnitude;
}

i64 engine::clamp_top(i64 requested, i64 available) {
  return requested < available ? requested : available;
}
