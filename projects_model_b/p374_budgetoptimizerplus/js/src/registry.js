"use strict";

const { LexError } = require("./lexer");

function createRegistry() {
  const users = new Map();

  function add(user) {
    if (users.has(user.id)) throw new LexError("EXISTS");
    users.set(user.id, user);
  }

  function get(uid) {
    if (!users.has(uid)) throw new LexError("NOT_FOUND");
    return users.get(uid);
  }

  function snapshot(uid) {
    const user = get(uid);
    return {
      id: user.id, name: user.name, income: user.income,
      savings: user.savings, status: user.status,
      budgets: new Map(user.budgets), spends: new Map(user.spends),
    };
  }

  function restore(uid, snapshotValue) {
    users.set(uid, snapshotValue);
  }

  function totalSpent(user) {
    let total = 0;
    for (const value of user.spends.values()) total += value;
    return total;
  }

  function totalLimit(user) {
    let total = 0;
    for (const value of user.budgets.values()) total += value;
    return total;
  }

  return { users, add, get, snapshot, restore, totalSpent, totalLimit };
}

module.exports = { createRegistry };
