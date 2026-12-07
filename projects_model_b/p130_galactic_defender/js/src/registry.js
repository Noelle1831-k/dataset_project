"use strict";

const { ACTIVE } = require("./domain");

function createRegistry() {
  let initialized = false;
  let galaxy = "";
  let pilots = {};
  let sectors = {};

  function reset(name) {
    initialized = true;
    galaxy = name;
    pilots = {};
    sectors = {};
  }

  function addPilot(pilot) {
    pilots[pilot.ident] = pilot;
  }

  function addSector(sector) {
    sectors[sector.ident] = sector;
  }

  function pilot(ident) {
    return Object.prototype.hasOwnProperty.call(pilots, ident) ? pilots[ident] : null;
  }

  function sector(ident) {
    return Object.prototype.hasOwnProperty.call(sectors, ident) ? sectors[ident] : null;
  }

  function counts() {
    const active = Object.values(pilots).filter((p) => p.status === ACTIVE).length;
    return [Object.keys(pilots).length, active, Object.keys(sectors).length];
  }

  function snapshot() {
    return {
      initialized, galaxy,
      pilots: JSON.parse(JSON.stringify(pilots)),
      sectors: JSON.parse(JSON.stringify(sectors)),
    };
  }

  function restore(state) {
    initialized = state.initialized;
    galaxy = state.galaxy;
    pilots = state.pilots;
    sectors = state.sectors;
  }

  return {
    reset, addPilot, addSector, pilot, sector, counts, snapshot, restore,
    get initialized() { return initialized; },
    get galaxy() { return galaxy; },
    get pilots() { return pilots; },
    get sectors() { return sectors; },
  };
}

module.exports = { createRegistry };
