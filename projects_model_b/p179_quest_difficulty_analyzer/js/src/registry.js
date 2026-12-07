'use strict';

const { TIER_NAMES } = require('./domain');

function createRegistry() {
  const index = new Map();

  function count() {
    return index.size;
  }

  function get(qid) {
    return index.get(qid);
  }

  function contains(qid) {
    return index.has(qid);
  }

  function put(quest) {
    index.set(quest.qid, quest);
  }

  function remove(qid) {
    return index.delete(qid);
  }

  function quests() {
    const ids = Array.from(index.keys()).sort();
    const result = [];
    for (let pos = 0; pos < ids.length; pos += 1) {
      result.push(index.get(ids[pos]));
    }
    return result;
  }

  function tierCounts() {
    const totals = TIER_NAMES.map(() => 0);
    for (const quest of index.values()) {
      const slot = TIER_NAMES.indexOf(quest.tier());
      totals[slot] += 1;
    }
    return totals;
  }

  return { count, get, contains, put, remove, quests, tierCounts };
}

module.exports = { createRegistry };
