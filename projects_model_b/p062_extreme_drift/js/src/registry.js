"use strict";

const { MAX_DRIVERS } = require("./domain");
const { LexError } = require("./lexer");

function createRegistry() {
  const drivers = new Map();
  let session = null;

  function count() {
    return drivers.size;
  }

  function has(driverId) {
    return drivers.has(driverId);
  }

  function get(driverId) {
    const driver = drivers.get(driverId);
    if (driver === undefined) {
      throw new LexError("NO_DRIVER");
    }
    return driver;
  }

  function add(driver) {
    if (drivers.has(driver.id)) {
      throw new LexError("DUP");
    }
    if (drivers.size >= MAX_DRIVERS) {
      throw new LexError("LIMIT");
    }
    drivers.set(driver.id, driver);
  }

  function allDrivers() {
    return Array.from(drivers.values());
  }

  function totalRuns() {
    let total = 0;
    for (const driver of drivers.values()) {
      total += driver.runs;
    }
    return total;
  }

  function snapshot() {
    const rows = [];
    for (const driver of drivers.values()) {
      rows.push({ ...driver });
    }
    return { drivers: rows, session: session === null ? null : { ...session } };
  }

  function restore(snap) {
    drivers.clear();
    for (const row of snap.drivers) {
      drivers.set(row.id, { ...row });
    }
    session = snap.session === null ? null : { ...snap.session };
  }

  function setSession(next) {
    session = next;
  }

  function getSession() {
    return session;
  }

  return {
    count,
    has,
    get,
    add,
    allDrivers,
    totalRuns,
    snapshot,
    restore,
    setSession,
    getSession,
  };
}

module.exports = { createRegistry };
