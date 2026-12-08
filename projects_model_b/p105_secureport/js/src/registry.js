'use strict';

const { cloneEntry, isBlocked } = require('./domain');

function createRegistry() {
  const items = new Map();

  function get(ident) {
    return items.get(ident);
  }

  function contains(ident) {
    return items.has(ident);
  }

  function add(entry) {
    if (items.has(entry.ident)) return false;
    items.set(entry.ident, entry);
    return true;
  }

  function remove(ident) {
    const entry = items.get(ident);
    if (entry === undefined || !entry.active) return false;
    entry.active = false;
    return true;
  }

  function all() {
    return Array.from(items.keys()).sort().map((key) => items.get(key));
  }

  function active() {
    return all().filter((entry) => entry.active);
  }

  function counters() {
    const current = active();
    return { active: current.length, blocked: current.filter(isBlocked).length };
  }

  function snapshot() {
    return all().map(cloneEntry);
  }

  function restore(state) {
    items.clear();
    for (const entry of state) items.set(entry.ident, cloneEntry(entry));
  }

  return { get, contains, add, remove, all, active, counters, snapshot, restore };
}

module.exports = { createRegistry };
