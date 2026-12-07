"use strict";

const { snapshotRacer, racerFromSnapshot } = require("./domain");

function createRegistry(initialMax = 8) {
  let maxRacers = initialMax;
  let racers = [];
  let results = [];

  function reset(nextMax) {
    maxRacers = nextMax;
    racers = [];
    results = [];
  }

  function limit() {
    return maxRacers;
  }

  function count() {
    return racers.length;
  }

  function add(racer) {
    if (racers.length >= maxRacers) return false;
    racers.push(racer);
    return true;
  }

  function find(rid) {
    for (let i = 0; i < racers.length; i += 1) {
      if (racers[i].rid === rid) return racers[i];
    }
    return undefined;
  }

  function all() {
    return racers;
  }

  function record(racer, score, busted) {
    results.push({
      rid: racer.rid, klass: racer.klass, score, busted,
    });
  }

  function snapshot() {
    return { racers: racers.map((r) => snapshotRacer(r)), resultCount: results.length };
  }

  function restore(state) {
    racers = state.racers.map(racerFromSnapshot);
    results = results.slice(0, state.resultCount);
  }

  function getResults() {
    return results;
  }

  return { reset, limit, count, add, find, all, record, snapshot, restore, getResults };
}

module.exports = { createRegistry };
