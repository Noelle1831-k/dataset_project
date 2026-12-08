"use strict";

const { createSquad, restoreSquad, squadSnapshot } = require("./domain");

function createRegistry() {
  let squads = {};

  function clear() {
    squads = {};
  }

  function add(squad) {
    if (Object.prototype.hasOwnProperty.call(squads, squad.sid)) return false;
    squads[squad.sid] = squad;
    return true;
  }

  function get(sid) {
    return Object.prototype.hasOwnProperty.call(squads, sid) ? squads[sid] : undefined;
  }

  function total() {
    return Object.keys(squads).length;
  }

  function all() {
    return Object.keys(squads).map((sid) => squads[sid]);
  }

  function inSector(sector) {
    return all().filter((squad) => squad.sector === sector)
      .sort((left, right) => (left.sid < right.sid ? -1 : left.sid > right.sid ? 1 : 0));
  }

  function sectorCount() {
    return new Set(all().map((squad) => squad.sector)).size;
  }

  function snapshot() {
    const frozen = {};
    for (const sid of Object.keys(squads)) frozen[sid] = squadSnapshot(squads[sid]);
    return frozen;
  }

  function restore(raw) {
    squads = {};
    for (const sid of Object.keys(raw)) squads[sid] = restoreSquad(raw[sid]);
  }

  return { clear, add, get, total, all, inSector, sectorCount, snapshot, restore };
}

module.exports = { createRegistry };
