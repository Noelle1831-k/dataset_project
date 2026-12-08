"use strict";

const { ProtocolError } = require("./lexer");
const { MODES } = require("./domain");

function createRegistry() {
  const items = new Map();

  function mustGet(id) {
    if (!items.has(id)) {
      throw new ProtocolError("ERR NOT_FOUND");
    }
    return items.get(id);
  }

  return {
    contains(id) {
      return items.has(id);
    },
    add(trip) {
      if (items.has(trip.id)) {
        throw new ProtocolError("ERR DUP_ID");
      }
      items.set(trip.id, trip);
    },
    get(id) {
      return mustGet(id);
    },
    replace(trip) {
      mustGet(trip.id);
      items.set(trip.id, trip);
    },
    remove(id) {
      mustGet(id);
      items.delete(id);
    },
    allTrips() {
      return Array.from(items.values());
    },
    size() {
      return items.size;
    },
    snapshot() {
      return Array.from(items.values());
    },
    restore(trips) {
      items.clear();
      for (const trip of trips) {
        items.set(trip.id, trip);
      }
    },
    modeCounts() {
      const counts = {};
      for (const mode of MODES) {
        counts[mode] = 0;
      }
      for (const trip of items.values()) {
        counts[trip.mode] += 1;
      }
      return counts;
    },
  };
}

module.exports = { createRegistry };
