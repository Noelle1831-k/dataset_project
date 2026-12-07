"use strict";

function createRegistry() {
  let items = [];
  let nextId = 1;

  function reset() {
    items = [];
    nextId = 1;
  }

  function add(alien) {
    items.push(alien);
    nextId = Math.max(nextId, alien.aid + 1);
    return alien;
  }

  function get(aid) {
    return items.find((alien) => alien.aid === aid);
  }

  function allSorted() {
    return items.slice().sort((left, right) => left.aid - right.aid);
  }

  function aliveSorted() {
    return allSorted().filter((alien) => alien.alive);
  }

  function count() {
    return items.length;
  }

  function aliveCount() {
    return items.reduce((total, alien) => total + (alien.alive ? 1 : 0), 0);
  }

  function hpTotal() {
    return items.reduce((total, alien) => total + alien.hp, 0);
  }

  function exportData() {
    return {
      nextId,
      rows: allSorted().map((alien) => ({ ...alien })),
    };
  }

  function restore(payload) {
    items = payload.rows.map((row) => ({ ...row }));
    nextId = payload.nextId;
  }

  return { reset, add, get, allSorted, aliveSorted, count, aliveCount, hpTotal, exportData, restore, maxAliens: 20 };
}

module.exports = { createRegistry };
