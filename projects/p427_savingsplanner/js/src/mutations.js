"use strict";

const { INT_LIMIT } = require("./parser");
const { MONEY_LIMIT, makeAccount } = require("./store");
const { makeRecord } = require("./history");

function openAccount(store, hist, id, name, target) {
  if (store.has(id)) {
    return ["ERR DUPID"];
  }
  if (store.isFull()) {
    return ["ERR LIMIT"];
  }
  if (target < 0 || target > MONEY_LIMIT) {
    return ["ERR RANGE"];
  }
  hist.push(makeRecord("OPEN", id, false, null));
  store.add(makeAccount(id, name, target));
  store.opCount += 1;
  return ["OK OPEN " + id];
}

function deposit(store, hist, id, amount) {
  const acc = store.get(id);
  if (acc === undefined) {
    return ["ERR NOTFOUND"];
  }
  if (amount <= 0) {
    return ["ERR RANGE"];
  }
  if (acc.balance + amount > INT_LIMIT) {
    return ["ERR RANGE"];
  }
  hist.push(makeRecord("DEPOSIT", id, true, acc));
  acc.balance += amount;
  store.opCount += 1;
  return ["OK DEPOSIT " + id + " " + String(acc.balance)];
}

function withdraw(store, hist, id, amount) {
  const acc = store.get(id);
  if (acc === undefined) {
    return ["ERR NOTFOUND"];
  }
  if (amount <= 0) {
    return ["ERR RANGE"];
  }
  if (amount > acc.balance) {
    return ["ERR INSUFFICIENT"];
  }
  hist.push(makeRecord("WITHDRAW", id, true, acc));
  acc.balance -= amount;
  store.opCount += 1;
  return ["OK WITHDRAW " + id + " " + String(acc.balance)];
}

function setGoal(store, hist, id, target) {
  const acc = store.get(id);
  if (acc === undefined) {
    return ["ERR NOTFOUND"];
  }
  if (target < 0 || target > MONEY_LIMIT) {
    return ["ERR RANGE"];
  }
  hist.push(makeRecord("SETGOAL", id, true, acc));
  acc.target = target;
  store.opCount += 1;
  return ["OK SETGOAL " + id + " " + String(target)];
}

function undo(store, hist) {
  const record = hist.pop();
  if (record === null) {
    return ["ERR UNDO_EMPTY"];
  }
  if (!record.existed) {
    store.remove(record.id);
  } else {
    const prior = record.account;
    const acc = store.get(record.id);
    if (acc === undefined) {
      store.add({
        id: prior.id,
        name: prior.name,
        balance: prior.balance,
        target: prior.target,
      });
    } else {
      acc.name = prior.name;
      acc.balance = prior.balance;
      acc.target = prior.target;
    }
  }
  return ["OK UNDO " + record.kind + " " + record.id];
}

module.exports = { openAccount, deposit, withdraw, setGoal, undo };
