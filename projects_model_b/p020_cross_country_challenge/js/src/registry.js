"use strict";

const domain = require("./domain");

function createRegistry() {
  // Indexed rig repository with aggregate counters and snapshot support.
  let vehicles = new Map();
  let results = [];
  let seq = 0;

  function size() {
    return vehicles.size;
  }

  function atLimit() {
    return vehicles.size >= domain.MAX_RIGS;
  }

  function resultLimit() {
    return results.length >= domain.MAX_RESULTS;
  }

  function add(vehicle) {
    vehicles.set(vehicle.vid, vehicle);
    return vehicle;
  }

  function get(vid) {
    return vehicles.has(vid) ? vehicles.get(vid) : null;
  }

  function tuned(vid, power, grip) {
    // Replace rather than mutate so older journal snapshots stay intact.
    const base = vehicles.get(vid);
    const fresh = { vid: base.vid, cls: base.cls, power, grip, durability: base.durability };
    vehicles.set(vid, fresh);
    return fresh;
  }

  function nextSeq() {
    seq += 1;
    return seq;
  }

  function addResult(vid, stage, time) {
    const record = { vid, stage, time, seq: nextSeq() };
    results.push(record);
    return record;
  }

  function bestTime(vid, stage) {
    let best = null;
    for (const record of results) {
      if (record.vid !== vid || record.stage !== stage) {
        continue;
      }
      if (best === null || record.time < best) {
        best = record.time;
      }
    }
    return best;
  }

  function rigStages(vid) {
    // Canonical stage ordering, independent of insertion order.
    const raced = new Set();
    for (const record of results) {
      if (record.vid === vid) {
        raced.add(record.stage);
      }
    }
    return domain.STAGES.filter((stage) => raced.has(stage));
  }

  function snapshot() {
    return { vehicles: new Map(vehicles), results: results.map((r) => ({ ...r })), seq };
  }

  function restore(snapshot) {
    vehicles = new Map(snapshot.vehicles);
    results = snapshot.results.map((r) => ({ ...r }));
    seq = snapshot.seq;
  }

  function allResults() {
    return results;
  }

  function vehiclesMap() {
    // Read-only view of the rig index for predicate filters.
    return vehicles;
  }

  return {
    size, atLimit, resultLimit, add, get, tuned, addResult, bestTime,
    rigStages, snapshot, restore, allResults, vehiclesMap,
  };
}

module.exports = { createRegistry };
