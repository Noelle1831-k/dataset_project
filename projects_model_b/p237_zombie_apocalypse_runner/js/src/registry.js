"use strict";

const { STATUS_ACTIVE, STATUS_DOWNED, STATUS_EXTRACTED, cloneRunner } = require("./domain");

function createRegistry() {
  const state = { order: [], items: {}, tick: 0 };

  function add(runner) {
    state.items[runner.rid] = runner;
    state.order.push(runner.rid);
    return runner;
  }

  function get(rid) {
    const runner = state.items[rid];
    return runner === undefined ? null : runner;
  }

  function all() {
    return state.order.map((rid) => state.items[rid]);
  }

  function count() {
    return state.order.length;
  }

  function statusCounts() {
    const counts = { [STATUS_ACTIVE]: 0, [STATUS_DOWNED]: 0, [STATUS_EXTRACTED]: 0 };
    for (const runner of all()) {
      counts[runner.status] += 1;
    }
    return counts;
  }

  function advanceTick() {
    state.tick += 1;
    return state.tick;
  }

  function tickValue() {
    return state.tick;
  }

  function snapshot() {
    return { tick: state.tick, runners: all().map((runner) => cloneRunner(runner)) };
  }

  function restore(snapshot) {
    state.tick = snapshot.tick;
    state.order = [];
    state.items = {};
    for (const saved of snapshot.runners) {
      const runner = cloneRunner(saved);
      state.items[runner.rid] = runner;
      state.order.push(runner.rid);
    }
  }

  return { add, get, all, count, statusCounts, advanceTick, tickValue, snapshot, restore };
}

module.exports = { createRegistry };
