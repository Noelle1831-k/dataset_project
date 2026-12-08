"use strict";

const { DomainError, createQuest } = require("./domain");

function compareIds(left, right) {
  if (left.qid() < right.qid()) return -1;
  if (left.qid() > right.qid()) return 1;
  return 0;
}

function createRegistry() {
  const quests = new Map();
  let registered = 0;
  let removed = 0;

  return {
    count() { return quests.size; },
    get(qid) {
      const quest = quests.get(qid);
      if (quest === undefined) throw new DomainError("NOT_FOUND", `unknown quest ${qid}`);
      return quest;
    },
    find(qid) { return quests.get(qid); },
    add(quest) {
      if (quests.has(quest.qid())) throw new DomainError("DUPLICATE", `quest ${quest.qid()} exists`);
      quests.set(quest.qid(), quest);
      registered += 1;
    },
    replace(quest) {
      if (!quests.has(quest.qid())) throw new DomainError("NOT_FOUND", `unknown quest ${quest.qid()}`);
      quests.set(quest.qid(), quest);
    },
    remove(qid) {
      const quest = this.get(qid);
      quests.delete(qid);
      removed += 1;
      return quest;
    },
    all() { return Array.from(quests.values()).sort(compareIds); },
    ids() { return Array.from(quests.keys()).sort(); },
    restore(values) { quests.set(values.id, createQuest(values)); },
    clear() { quests.clear(); },
    counters() { return { registered, removed }; },
  };
}

module.exports = { compareIds, createRegistry };
