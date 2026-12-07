"use strict";

const { ACTIVE, ROUTED, unitPayload, unitFromPayload } = require("./domain");

function createRegistry() {
  const state = {
    units: {},
    theater: null,
    target: 0,
    initialized: false,
    mutations: 0,
  };

  function reset(theater, target) {
    state.units = {};
    state.theater = theater;
    state.target = target;
    state.initialized = true;
    state.mutations = 0;
  }

  function add(unit) {
    state.units[unit.uid] = unit;
    state.mutations += 1;
  }

  function get(uid) {
    return state.units[uid];
  }

  function exists(uid) {
    return Object.hasOwn(state.units, uid);
  }

  function allUnits() {
    return Object.keys(state.units).sort().map((uid) => state.units[uid]);
  }

  function factionUnits(faction) {
    return allUnits().filter((unit) => unit.faction === faction);
  }

  function counts() {
    const total = Object.keys(state.units).length;
    const active = Object.values(state.units)
      .filter((unit) => unit.status === ACTIVE).length;
    return [total, active, total - active];
  }

  function snapshot() {
    return {
      theater: state.theater,
      target: state.target,
      initialized: state.initialized,
      mutations: state.mutations,
      units: Object.keys(state.units).sort()
        .map((uid) => unitPayload(state.units[uid])),
    };
  }

  function restore(image) {
    state.theater = image.theater;
    state.target = image.target;
    state.initialized = image.initialized;
    state.mutations = image.mutations;
    state.units = {};
    for (const payload of image.units) {
      const unit = unitFromPayload(payload);
      state.units[unit.uid] = unit;
    }
  }

  function statusCount(status) {
    return Object.values(state.units)
      .filter((unit) => unit.status === status).length;
  }

  function routedCount() {
    return statusCount(ROUTED);
  }

  return {
    state,
    reset,
    add,
    get,
    exists,
    allUnits,
    factionUnits,
    counts,
    snapshot,
    restore,
    statusCount,
    routedCount,
  };
}

module.exports = { createRegistry };
