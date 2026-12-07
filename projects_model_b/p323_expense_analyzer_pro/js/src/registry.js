"use strict";
// Indexed record repository with budgets and aggregate counters.
const domain = require("./domain");

function createRegistry() {
  const records = new Map();
  const order = [];
  const budgets = new Map();
  let totalCents = 0;

  function count() {
    return records.size;
  }

  function has(rid) {
    return records.has(rid);
  }

  function get(rid) {
    return records.get(rid);
  }

  function insert(rec) {
    if (records.has(rec.rid) || records.size >= domain.MAX_RECORDS) return false;
    records.set(rec.rid, rec);
    order.push(rec.rid);
    totalCents += rec.cents;
    return true;
  }

  function replace(rid, rec) {
    const old = records.get(rid);
    if (old === undefined) return false;
    totalCents += rec.cents - old.cents;
    records.set(rid, rec);
    return true;
  }

  function remove(rid) {
    const old = records.get(rid);
    if (old === undefined) return false;
    records.delete(rid);
    const at = order.indexOf(rid);
    if (at >= 0) order.splice(at, 1);
    totalCents -= old.cents;
    return true;
  }

  function setBudget(category, cents) {
    if (!budgets.has(category) && budgets.size >= domain.MAX_CATS) return false;
    budgets.set(category, cents);
    return true;
  }

  function budgetOf(category) {
    return budgets.has(category) ? budgets.get(category) : 0;
  }

  function categories() {
    const names = new Set(budgets.keys());
    for (const rec of records.values()) names.add(rec.category);
    return Array.from(names).sort();
  }

  function spendByCategory() {
    const totals = new Map();
    for (const rec of records.values()) {
      totals.set(rec.category, (totals.get(rec.category) || 0) + rec.cents);
    }
    return totals;
  }

  function liveRecords() {
    const out = [];
    for (const rid of order) {
      const rec = records.get(rid);
      if (rec !== undefined) out.push(rec);
    }
    return out;
  }

  function snapshot() {
    const copy = new Map();
    for (const [rid, rec] of records) copy.set(rid, domain.cloneExpense(rec));
    return { records: copy, order: order.slice(), budgets: new Map(budgets) };
  }

  function restore(snap) {
    records.clear();
    order.length = 0;
    budgets.clear();
    for (const [rid, rec] of snap.records) records.set(rid, domain.cloneExpense(rec));
    for (const rid of snap.order) order.push(rid);
    for (const [name, cents] of snap.budgets) budgets.set(name, cents);
    recalc();
  }

  function recalc() {
    let total = 0;
    for (const rec of records.values()) total += rec.cents;
    totalCents = total;
  }

  return { count, has, get, insert, replace, remove, setBudget, budgetOf, categories,
    spendByCategory, liveRecords, snapshot, restore, recalc, total: () => totalCents };
}

module.exports = { createRegistry };
