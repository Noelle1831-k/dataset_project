"use strict";

function compareIdent(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const drivers = new Map();

  function add(driver) {
    drivers.set(driver.ident, driver);
    return driver;
  }

  function get(ident) {
    return drivers.get(ident);
  }

  function has(ident) {
    return drivers.has(ident);
  }

  function remove(ident) {
    const driver = drivers.get(ident);
    drivers.delete(ident);
    return driver;
  }

  function restore(driver) {
    drivers.set(driver.ident, driver);
    return driver;
  }

  function allDrivers() {
    return Array.from(drivers.values()).sort((a, b) => compareIdent(a.ident, b.ident));
  }

  function count() {
    return drivers.size;
  }

  function totalRuns() {
    return Array.from(drivers.values()).reduce((sum, driver) => sum + driver.runs, 0);
  }

  function snapshotState(driver) {
    if (driver === undefined || driver === null) return null;
    return [driver.car, driver.grip, driver.power, driver.style,
      driver.runs, driver.total, driver.best];
  }

  function materialize(snapshot) {
    const state = snapshot.state;
    return {
      ident: snapshot.id,
      car: state[0],
      grip: state[1],
      power: state[2],
      style: state[3],
      runs: state[4],
      total: state[5],
      best: state[6],
    };
  }

  return { add, get, has, remove, restore, allDrivers, count, totalRuns, snapshotState, materialize };
}

module.exports = { createRegistry };
