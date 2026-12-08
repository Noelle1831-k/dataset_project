"use strict";

function createRegistry() {
  const items = new Map();
  const order = [];
  const latencies = [];

  function add(exercise) {
    items.set(exercise.eid, exercise);
    order.push(exercise.eid);
  }

  function remove(eid) {
    if (!items.has(eid)) {
      return false;
    }
    items.delete(eid);
    const at = order.indexOf(eid);
    if (at >= 0) {
      order.splice(at, 1);
    }
    return true;
  }

  function get(eid) {
    return items.get(eid);
  }

  function restore(exercise) {
    items.set(exercise.eid, exercise);
  }

  function has(eid) {
    return items.has(eid);
  }

  function ids() {
    return order.slice();
  }

  function count() {
    return items.size;
  }

  function recordLatency(value) {
    latencies.push(value);
  }

  function latencyCount() {
    return latencies.length;
  }

  function truncateLatency(size) {
    if (size < 0) {
      latencies.length = 0;
      return;
    }
    latencies.length = Math.min(size, latencies.length);
  }

  function totalAttempts() {
    let sum = 0;
    for (const exercise of items.values()) {
      sum += exercise.attempts;
    }
    return sum;
  }

  function totalCorrect() {
    let sum = 0;
    for (const exercise of items.values()) {
      sum += exercise.correct;
    }
    return sum;
  }

  function sortedIds() {
    return Array.from(items.keys()).sort();
  }

  return {
    add,
    remove,
    get,
    restore,
    has,
    ids,
    count,
    recordLatency,
    latencyCount,
    truncateLatency,
    totalAttempts,
    totalCorrect,
    sortedIds,
    latencies
  };
}

module.exports = { createRegistry };
