"use strict";

// Indexed session repository preserving registration order.

const { cloneSession, outliersOf } = require("./domain");

function createRegistry() {
  const items = new Map();
  const order = [];

  function add(session) {
    if (items.has(session.sid)) {
      return false;
    }
    items.set(session.sid, session);
    order.push(session.sid);
    return true;
  }

  function get(sid) {
    return items.get(sid);
  }

  function remove(sid) {
    if (!items.has(sid)) {
      return false;
    }
    items.delete(sid);
    for (let index = order.length - 1; index >= 0; index -= 1) {
      if (order[index] === sid) {
        order.splice(index, 1);
      }
    }
    return true;
  }

  function sessions() {
    const rows = [];
    let index = 0;
    while (index < order.length) {
      const session = items.get(order[index]);
      if (session !== undefined) {
        rows.push(session);
      }
      index += 1;
    }
    return rows;
  }

  function sessionCount() {
    return items.size;
  }

  function totalTrials() {
    let total = 0;
    for (const session of sessions()) {
      total += session.trials.length;
    }
    return total;
  }

  function totalOutliers() {
    let total = 0;
    for (const session of sessions()) {
      total += outliersOf(session);
    }
    return total;
  }

  function countsByDomain() {
    const counts = { physics: 0, chemistry: 0, biology: 0 };
    for (const session of sessions()) {
      if (Object.prototype.hasOwnProperty.call(counts, session.domain)) {
        counts[session.domain] += 1;
      }
    }
    return counts;
  }

  function snapshot() {
    return sessions().map((session) => cloneSession(session));
  }

  function restore(frozen) {
    items.clear();
    order.length = 0;
    for (const session of frozen) {
      const copy = cloneSession(session);
      items.set(copy.sid, copy);
      order.push(copy.sid);
    }
  }

  return {
    add,
    get,
    remove,
    sessions,
    sessionCount,
    totalTrials,
    totalOutliers,
    countsByDomain,
    snapshot,
    restore,
  };
}

module.exports = { createRegistry };
