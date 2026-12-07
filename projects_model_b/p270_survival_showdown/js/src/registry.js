"use strict";
const { ENEMY_CAP } = require("./domain");

function createRegistry() {
  let items = new Map();
  let order = [];
  let active = 0;

  function add(enemy) {
    if (items.size >= ENEMY_CAP) {
      return "CAP";
    }
    if (items.has(enemy.ident)) {
      return "DUP_ID";
    }
    items.set(enemy.ident, enemy);
    order.push(enemy.ident);
    if (enemy.active) {
      active += 1;
    }
    return null;
  }

  function get(ident) {
    return items.get(ident);
  }

  function all() {
    return order.map((ident) => items.get(ident));
  }

  function activeCount() {
    return active;
  }

  function total() {
    return items.size;
  }

  function downCount() {
    return items.size - active;
  }

  function snapshot() {
    return order.map((ident) => items.get(ident));
  }

  function restore(enemies) {
    items = new Map();
    order = [];
    active = 0;
    for (const enemy of enemies) {
      items.set(enemy.ident, enemy);
      order.push(enemy.ident);
      if (enemy.active) {
        active += 1;
      }
    }
  }

  return { add, get, all, activeCount, total, downCount, snapshot, restore };
}

module.exports = { createRegistry };
