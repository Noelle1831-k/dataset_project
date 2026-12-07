#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add_account(const Account &value) {
  if (accounts.find(value.id) != accounts.end()) {
    throw Failure{"DUPLICATE"};
  }
  accounts[value.id] = value;
}

void Registry::put_budget(const Budget &value) {
  budgets[value.cat] = value;
}

void Registry::add_entry(const Entry &value) {
  if (entries.find(value.id) != entries.end()) {
    throw Failure{"DUPLICATE"};
  }
  entries[value.id] = value;
}

void Registry::add_goal(const Goal &value) {
  if (goals.find(value.id) != goals.end()) {
    throw Failure{"DUPLICATE"};
  }
  goals[value.id] = value;
}

const Account *Registry::find_account(const string &id) const {
  auto found = accounts.find(id);
  return found == accounts.end() ? nullptr : &found->second;
}

const Budget *Registry::find_budget(const string &cat) const {
  auto found = budgets.find(cat);
  return found == budgets.end() ? nullptr : &found->second;
}

const Entry *Registry::find_entry(const string &id) const {
  auto found = entries.find(id);
  return found == entries.end() ? nullptr : &found->second;
}

const Goal *Registry::find_goal(const string &id) const {
  auto found = goals.find(id);
  return found == goals.end() ? nullptr : &found->second;
}

const Account &Registry::account(const string &id) const {
  const Account *found = find_account(id);
  if (found == nullptr) {
    throw Failure{"NOT_FOUND"};
  }
  return *found;
}

Goal &Registry::goal(const string &id) {
  auto found = goals.find(id);
  if (found == goals.end()) {
    throw Failure{"NOT_FOUND"};
  }
  return found->second;
}

i64 Registry::category_spend(const string &cat) const {
  i64 total = 0;
  for (const auto &slot : entries) {
    if (slot.second.kind == "expense" && slot.second.cat == cat) {
      total += slot.second.amt;
    }
  }
  return total;
}

void Registry::drop(const string &collection, const string &key) {
  if (collection == "accounts") {
    if (accounts.erase(key) == 0) {
      throw Failure{"NOT_FOUND"};
    }
  } else if (collection == "budgets") {
    if (budgets.erase(key) == 0) {
      throw Failure{"NOT_FOUND"};
    }
  } else if (collection == "entries") {
    if (entries.erase(key) == 0) {
      throw Failure{"NOT_FOUND"};
    }
  } else if (goals.erase(key) == 0) {
    throw Failure{"NOT_FOUND"};
  }
}

void Registry::restore(const Record &record) {
  if (record.collection == "accounts") {
    if (record.before.existed) {
      accounts[record.key] = record.before.account;
    } else {
      accounts.erase(record.key);
    }
  } else if (record.collection == "budgets") {
    if (record.before.existed) {
      budgets[record.key] = record.before.budget;
    } else {
      budgets.erase(record.key);
    }
  } else if (record.collection == "entries") {
    if (record.before.existed) {
      entries[record.key] = record.before.entry;
    } else {
      entries.erase(record.key);
    }
  } else if (record.before.existed) {
    goals[record.key] = record.before.goal;
  } else {
    goals.erase(record.key);
  }
}
