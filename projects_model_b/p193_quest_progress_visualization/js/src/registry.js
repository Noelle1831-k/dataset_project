"use strict";

const { DomainError, STATUS_ACTIVE, STATUS_READY, STATUS_COMPLETED } = require("./domain");

const MAX_QUESTS = 64;

function createRegistry() {
  const items = new Map();
  const order = [];
  return {
    size() { return order.length; },
    isEmpty() { return order.length === 0; },
    add(quest) {
      if (items.has(quest.id)) throw new DomainError("DUPLICATE");
      if (order.length >= MAX_QUESTS) throw new DomainError("FULL");
      items.set(quest.id, quest);
      order.push(quest.id);
    },
    find(questId) { return items.get(questId); },
    require(questId) {
      const quest = items.get(questId);
      if (quest === undefined) throw new DomainError("NOT_FOUND");
      return quest;
    },
    allQuests() {
      const result = [];
      for (const questId of order) result.push(items.get(questId));
      return result;
    },
    statusCounts() {
      const counts = { [STATUS_ACTIVE]: 0, [STATUS_READY]: 0, [STATUS_COMPLETED]: 0 };
      for (const quest of this.allQuests()) counts[quest.status] += 1;
      return counts;
    },
    rewardTotal() {
      let total = 0;
      for (const quest of this.allQuests()) total += quest.reward;
      return total;
    }
  };
}

module.exports = { createRegistry, MAX_QUESTS };
