"use strict";

const MAX_SALES = 1000;
const MAX_GOALS = 128;

function createStore() {
  return {
    sales: new Map(),
    goals: new Map(),
    seq: 0,
    history: [],
  };
}

function makeSale(sid, rep, region, amount, units, month) {
  return {
    id: sid,
    rep: rep,
    region: region,
    amount: amount,
    units: units,
    month: month,
  };
}

function saleCount(ledger) {
  return ledger.sales.size;
}

function lookup(ledger, sid) {
  const rec = ledger.sales.get(sid);
  if (rec === undefined) {
    return null;
  }
  return rec;
}

function insertSale(ledger, rec) {
  ledger.sales.set(rec.id, rec);
  return rec;
}

function eraseSale(ledger, sid) {
  const rec = ledger.sales.get(sid);
  if (rec === undefined) {
    return null;
  }
  ledger.sales.delete(sid);
  return rec;
}

function listSales(ledger) {
  return Array.from(ledger.sales.values());
}

function getGoal(ledger, rep) {
  const target = ledger.goals.get(rep);
  if (target === undefined) {
    return null;
  }
  return target;
}

function hasGoal(ledger, rep) {
  return ledger.goals.has(rep);
}

function setGoal(ledger, rep, target) {
  ledger.goals.set(rep, target);
}

function dropGoal(ledger, rep) {
  ledger.goals.delete(rep);
}

function nextSeq(ledger) {
  ledger.seq += 1;
  return ledger.seq;
}

function cloneSale(rec) {
  if (rec === null) {
    return null;
  }
  return { ...rec };
}

module.exports = {
  MAX_SALES,
  MAX_GOALS,
  createStore,
  makeSale,
  saleCount,
  lookup,
  insertSale,
  eraseSale,
  listSales,
  getGoal,
  hasGoal,
  setGoal,
  dropGoal,
  nextSeq,
  cloneSale,
};
