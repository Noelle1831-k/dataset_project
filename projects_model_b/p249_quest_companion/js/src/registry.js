"use strict";

// Indexed repository factory: stable insertion order plus O(1) id lookup.

function createRegistry() {
  const items = new Map();
  const order = [];

  function insert(quest) {
    if (items.has(quest.id)) {
      throw new Error("exists");
    }
    items.set(quest.id, quest);
    order.push(quest.id);
  }

  function get(questId) {
    return items.has(questId) ? items.get(questId) : undefined;
  }

  function has(questId) {
    return items.has(questId);
  }

  function replace(quest) {
    if (!items.has(quest.id)) {
      throw new Error("missing");
    }
    items.set(quest.id, quest);
  }

  function allQuests() {
    return order.map((questId) => items.get(questId));
  }

  function size() {
    return order.length;
  }

  function statusCounts() {
    let active = 0;
    let paused = 0;
    let complete = 0;
    for (const quest of allQuests()) {
      if (quest.status === "ACTIVE") {
        active += 1;
      } else if (quest.status === "PAUSED") {
        paused += 1;
      } else {
        complete += 1;
      }
    }
    return { active, paused, complete };
  }

  function summary() {
    let totalDone = 0;
    let totalObjectives = 0;
    for (const quest of allQuests()) {
      totalDone += quest.done;
      totalObjectives += quest.objectives;
    }
    return { size: size(), totalDone, totalObjectives };
  }

  return { insert, get, has, replace, allQuests, size, statusCounts, summary };
}

module.exports = { createRegistry };
