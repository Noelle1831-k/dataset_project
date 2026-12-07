"use strict";

function createRegistry() {
  let records = new Map();
  let goals = new Map();

  function exists(ident) {
    return records.has(ident);
  }

  function get(ident) {
    return records.get(ident) || undefined;
  }

  function add(sale) {
    records.set(sale.id, sale);
  }

  function replace(sale) {
    records.set(sale.id, sale);
  }

  function remove(ident) {
    const sale = records.get(ident);
    records.delete(ident);
    return sale;
  }

  function goalFor(rep) {
    return goals.has(rep) ? goals.get(rep) : undefined;
  }

  function setGoal(rep, target) {
    goals.set(rep, target);
  }

  function forRep(rep) {
    return Array.from(records.values()).filter((sale) => sale.rep === rep);
  }

  function allRecords() {
    return Array.from(records.values());
  }

  function snapshot() {
    return { records: new Map(records), goals: new Map(goals) };
  }

  function restore(state) {
    records = new Map(state.records);
    goals = new Map(state.goals);
  }

  function totals() {
    const all = allRecords();
    const closed = all.filter((sale) => sale.status === "CLOSED").length;
    return { total: all.length, open: all.length - closed, closed };
  }

  return { exists, get, add, replace, remove, goalFor, setGoal, forRep, allRecords, snapshot, restore, totals };
}

module.exports = { createRegistry };
