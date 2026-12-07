"use strict";

// Map-backed skill repository; all emissions are cloned records.
const { cloneSkill } = require("./domain");

function createRegistry() {
  const items = new Map();

  function count() {
    return items.size;
  }

  function exists(skillId) {
    return items.has(skillId);
  }

  function add(skill) {
    items.set(skill.skill, cloneSkill(skill));
  }

  function get(skillId) {
    return items.has(skillId) ? cloneSkill(items.get(skillId)) : null;
  }

  function put(skill) {
    items.set(skill.skill, cloneSkill(skill));
  }

  function remove(skillId) {
    return items.delete(skillId);
  }

  function allItems() {
    const result = [];
    for (const item of items.values()) result.push(cloneSkill(item));
    return result;
  }

  function statusCounts() {
    const counts = { READY: 0, TRAINING: 0, BLOCKED: 0 };
    for (const item of items.values()) {
      const score = 100 + 3 * item.attr + 40 * item.complexity;
      const normalized = score + 2 * (100 - item.progression);
      const band = normalized <= 350 ? "READY" :
        normalized <= 650 ? "TRAINING" : "BLOCKED";
      counts[band] += 1;
    }
    return counts;
  }

  function snapshot() {
    const state = new Map();
    for (const [key, item] of items) state.set(key, cloneSkill(item));
    return state;
  }

  function restore(state) {
    items.clear();
    for (const [key, item] of state) items.set(key, cloneSkill(item));
  }

  return { count, exists, add, get, put, remove, allItems,
    statusCounts, snapshot, restore };
}

module.exports = { createRegistry };
