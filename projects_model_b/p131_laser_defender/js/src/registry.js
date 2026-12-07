"use strict";
// Indexed repository for hostile craft.

const { MAX_ENEMIES } = require("./domain");

function byThreatOrder(left, right) {
  if (left.distance !== right.distance) return left.distance - right.distance;
  return left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
}

function createRegistry(state) {
  function get(ident) {
    return state.enemies.find((enemy) => enemy.ident === ident) || null;
  }
  function add(enemy) {
    if (get(enemy.ident)) return "ERR EXISTS id=" + enemy.ident;
    if (state.enemies.length >= MAX_ENEMIES) return "ERR LIMIT arena full";
    state.enemies.push(enemy);
    state.totalSpawned += 1;
    return null;
  }
  function remove(ident) {
    const enemy = get(ident);
    if (!enemy) return null;
    state.enemies = state.enemies.filter((item) => item.ident !== ident);
    state.totalRemoved += 1;
    return enemy;
  }
  function ordered() {
    return state.enemies.slice().sort(byThreatOrder);
  }
  function laneRows() {
    const rows = [];
    for (let lane = 0; lane < 8; lane += 1) {
      const members = state.enemies.filter((item) => item.lane === lane);
      const nearest = members.length ? Math.min(...members.map((item) => item.distance)) : -1;
      const pressure = members.reduce((total, item) => total + item.speed, 0);
      rows.push([lane, members.length, nearest, pressure]);
    }
    return rows;
  }
  return { get, add, remove, ordered, laneRows };
}

module.exports = { createRegistry, byThreatOrder };
