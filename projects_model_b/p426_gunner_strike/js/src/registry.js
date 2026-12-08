"use strict";

function createRegistry(initial = []) {
  // Indexed repository; methods are closures over one roster.
  let enemies = [];
  let byId = new Map();

  function replace(next) {
    enemies = next.slice();
    byId = new Map(enemies.map((enemy) => [enemy.eid, enemy]));
  }

  function get(eid) {
    return byId.get(eid);
  }

  function alive() {
    return enemies.filter((enemy) => enemy.status === "alive");
  }

  function dead() {
    return enemies.filter((enemy) => enemy.status === "dead");
  }

  function count(status) {
    if (status === undefined) return enemies.length;
    return enemies.filter((enemy) => enemy.status === status).length;
  }

  function hpTotal() {
    let total = 0;
    for (const enemy of enemies) total += enemy.hp;
    return total;
  }

  function roster() {
    return enemies;
  }

  replace(initial);
  return { replace, get, alive, dead, count, hpTotal, roster };
}

module.exports = { createRegistry };
