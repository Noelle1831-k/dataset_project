"use strict";

const { copySkill } = require("./domain");

function createRegistry() {
  const items = Object.create(null);

  function add(record) {
    items[record.sid] = record;
  }

  function get(sid) {
    return items[sid];
  }

  function remove(sid) {
    delete items[sid];
  }

  function all() {
    return Object.keys(items).map((sid) => items[sid]);
  }

  function count() {
    return Object.keys(items).length;
  }

  function snapshot() {
    const state = Object.create(null);
    for (const sid of Object.keys(items)) state[sid] = copySkill(items[sid]);
    return state;
  }

  function restore(state) {
    for (const sid of Object.keys(items)) delete items[sid];
    for (const sid of Object.keys(state)) items[sid] = copySkill(state[sid]);
  }

  return { add, get, remove, all, count, snapshot, restore };
}

module.exports = { createRegistry };
