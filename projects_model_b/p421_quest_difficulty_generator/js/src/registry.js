"use strict";
// Indexed quest repository with aggregate counters.
const { cloneQuest } = require("./domain");

function createRegistry() {
  const items = new Map();

  function count() {
    return items.size;
  }

  function add(quest) {
    if (items.has(quest.qid)) return false;
    items.set(quest.qid, cloneQuest(quest));
    return true;
  }

  function get(qid) {
    const quest = items.get(qid);
    return quest === undefined ? undefined : cloneQuest(quest);
  }

  function replace(quest) {
    if (!items.has(quest.qid)) return false;
    items.set(quest.qid, cloneQuest(quest));
    return true;
  }

  function remove(qid) {
    if (!items.has(qid)) return undefined;
    const quest = items.get(qid);
    items.delete(qid);
    return cloneQuest(quest);
  }

  function all() {
    return Array.from(items.values(), (quest) => cloneQuest(quest));
  }

  function aggregateCounters() {
    const values = Array.from(items.values(), (quest) => quest.score);
    if (values.length === 0) return { count: 0, total: 0, min: 0, max: 0 };
    return {
      count: values.length,
      total: values.reduce((total, value) => total + value, 0),
      min: Math.min(...values),
      max: Math.max(...values),
    };
  }

  return { count, add, get, replace, remove, all, aggregateCounters };
}

module.exports = { createRegistry };
