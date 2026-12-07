"use strict";

const domain = require("./domain");

function createRegistry() {
  const items = new Map();
  let registrations = 0;
  let mutations = 0;

  function add(match) {
    items.set(match.id, match);
    registrations += 1;
    mutations += 1;
  }

  function get(matchId) {
    return items.has(matchId) ? items.get(matchId) : undefined;
  }

  function has(matchId) {
    return items.has(matchId);
  }

  function remove(matchId) {
    const current = get(matchId);
    items.delete(matchId);
    return current;
  }

  function count() {
    return items.size;
  }

  function recordedCount() {
    let total = 0;
    for (const match of items.values()) {
      if (domain.isRecorded(match)) {
        total += 1;
      }
    }
    return total;
  }

  function pendingCount() {
    return count() - recordedCount();
  }

  function ids() {
    return Array.from(items.keys()).sort();
  }

  function allMatches() {
    return ids().map((matchId) => items.get(matchId));
  }

  function snapshotOf(matchId) {
    const current = get(matchId);
    return {
      id: matchId,
      present: current !== undefined,
      record: current !== undefined ? domain.copyMatch(current) : null,
    };
  }

  function restore(snapshot) {
    if (snapshot.present) {
      items.set(snapshot.id, domain.copyMatch(snapshot.record));
    } else {
      items.delete(snapshot.id);
    }
    mutations += 1;
  }

  return {
    add, get, has, remove, count, recordedCount, pendingCount,
    ids, allMatches, snapshotOf, restore,
    stats() {
      return { registrations, mutations };
    },
  };
}

module.exports = { createRegistry };
