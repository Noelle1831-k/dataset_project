"use strict";

const { createProvince } = require("./domain");

function cloneRecord(record) {
  return { ...record };
}

function createRegistry() {
  let initialized = false;
  let turn = 0;
  let provinces = {};
  let armies = {};

  function addArmy(aid, owner, strength) {
    const army = { aid, owner, strength, location: "reserve" };
    armies[aid] = army;
    return army;
  }

  return {
    get initialized() { return initialized; },
    get turn() { return turn; },
    createWorld(count) {
      provinces = {};
      for (let index = 1; index <= count; index += 1) {
        const province = createProvince(index);
        provinces[province.pid] = province;
      }
      armies = {};
      turn = 0;
      initialized = true;
    },
    addArmy,
    getProvince(pid) { return pid === undefined ? undefined : provinces[pid]; },
    getArmy(aid) { return aid === undefined ? undefined : armies[aid]; },
    removeArmy(aid) { delete armies[aid]; },
    advanceTurn() { turn += 1; return turn; },
    ownerNames() {
      const names = new Set();
      Object.values(provinces).forEach((province) => {
        if (province.owner !== "none") names.add(province.owner);
      });
      Object.values(armies).forEach((army) => names.add(army.owner));
      return Array.from(names).sort();
    },
    snapshot() {
      const savedProvinces = {};
      Object.keys(provinces).forEach((key) => { savedProvinces[key] = cloneRecord(provinces[key]); });
      const savedArmies = {};
      Object.keys(armies).forEach((key) => { savedArmies[key] = cloneRecord(armies[key]); });
      return { initialized, turn, provinces: savedProvinces, armies: savedArmies };
    },
    restore(state) {
      initialized = state.initialized;
      turn = state.turn;
      provinces = {};
      Object.keys(state.provinces).forEach((key) => { provinces[key] = cloneRecord(state.provinces[key]); });
      armies = {};
      Object.keys(state.armies).forEach((key) => { armies[key] = cloneRecord(state.armies[key]); });
    },
    totals() {
      const values = Object.values(provinces);
      return [values.length, Object.keys(armies).length, values.reduce((sum, p) => sum + p.garrison, 0)];
    },
  };
}

module.exports = { createRegistry };
