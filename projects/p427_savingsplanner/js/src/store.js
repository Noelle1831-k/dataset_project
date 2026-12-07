"use strict";

const MAX_ACCOUNTS = 256;
const MONEY_LIMIT = 100000000000;

function makeAccount(id, name, target) {
  return { id: id, name: name, balance: 0, target: target };
}

class Store {
  constructor() {
    this.accounts = new Map();
    this.opCount = 0;
  }

  count() {
    return this.accounts.size;
  }

  has(id) {
    return this.accounts.has(id);
  }

  get(id) {
    if (!this.accounts.has(id)) {
      return undefined;
    }
    return this.accounts.get(id);
  }

  add(account) {
    this.accounts.set(account.id, account);
  }

  remove(id) {
    this.accounts.delete(id);
  }

  isFull() {
    return this.accounts.size >= MAX_ACCOUNTS;
  }

  snapshot() {
    const keys = Array.from(this.accounts.keys()).sort();
    const rows = [];
    for (const key of keys) {
      rows.push(this.accounts.get(key));
    }
    return rows;
  }

  totals() {
    let totalBalance = 0;
    let totalTarget = 0;
    for (const acc of this.accounts.values()) {
      totalBalance += acc.balance;
      totalTarget += acc.target;
    }
    return { balance: totalBalance, target: totalTarget };
  }

  balances() {
    const values = [];
    for (const acc of this.accounts.values()) {
      values.push(acc.balance);
    }
    values.sort((a, b) => a - b);
    return values;
  }
}

module.exports = { MAX_ACCOUNTS, MONEY_LIMIT, makeAccount, Store };
