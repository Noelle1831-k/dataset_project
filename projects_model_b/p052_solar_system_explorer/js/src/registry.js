'use strict';

const { cloneMission } = require('./domain');

function createRegistry() {
  const missions = new Map();

  function add(mission) {
    missions.set(mission.mid, mission);
  }

  function get(mid) {
    return missions.get(mid);
  }

  function all() {
    return Array.from(missions.values());
  }

  function count() {
    return missions.size;
  }

  function snapshot() {
    return all().map((mission) => cloneMission(mission));
  }

  function restore(rows) {
    missions.clear();
    for (const mission of rows) missions.set(mission.mid, cloneMission(mission));
  }

  return { add, get, all, count, snapshot, restore };
}

module.exports = { createRegistry };
