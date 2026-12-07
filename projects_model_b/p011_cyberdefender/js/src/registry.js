"use strict";

const { cloneThreat } = require("./domain");

function createRegistry() {
  const records = {};
  let mutationCount = 0;

  function has(tid) {
    return Object.prototype.hasOwnProperty.call(records, tid);
  }

  return {
    has: has,

    get(tid) {
      return has(tid) ? records[tid] : undefined;
    },

    add(threat) {
      records[threat.id] = threat;
      mutationCount += 1;
    },

    put(threat) {
      records[threat.id] = threat;
      mutationCount += 1;
    },

    remove(tid) {
      if (!has(tid)) {
        return false;
      }
      delete records[tid];
      mutationCount += 1;
      return true;
    },

    ids() {
      return Object.keys(records).sort();
    },

    snapshot() {
      return Object.keys(records).sort().map((tid) => cloneThreat(records[tid]));
    },

    count() {
      return Object.keys(records).length;
    },

    mutations() {
      return mutationCount;
    },

    statusCounts() {
      const counts = { OPEN: 0, MITIGATED: 0, IGNORED: 0 };
      for (const tid of Object.keys(records)) {
        counts[records[tid].status] += 1;
      }
      return counts;
    }
  };
}

module.exports = { createRegistry };
