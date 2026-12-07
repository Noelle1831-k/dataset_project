"use strict";

const MAX_HISTORY = 200;

function makeRecord(kind, id, existed, account) {
  let prior = null;
  if (account !== null && account !== undefined) {
    prior = {
      id: account.id,
      name: account.name,
      balance: account.balance,
      target: account.target,
    };
  }
  return { kind: kind, id: id, existed: existed, account: prior };
}

class History {
  constructor() {
    this.records = [];
  }

  depth() {
    return this.records.length;
  }

  push(record) {
    this.records.push(record);
    if (this.records.length > MAX_HISTORY) {
      this.records.shift();
    }
  }

  pop() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }

  clear() {
    while (this.records.length > 0) {
      this.records.pop();
    }
  }
}

module.exports = { MAX_HISTORY, makeRecord, History };
