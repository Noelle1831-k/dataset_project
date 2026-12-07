"use strict";

class Quest {
  constructor(qid, enemy, skills, timeLimit) {
    this.qid = qid;
    this.enemy = enemy;
    this.skills = skills;
    this.timeLimit = timeLimit;
    this.revision = 0;
    this.deleted = false;
  }

  snapshot() {
    return {
      enemy: this.enemy,
      skills: this.skills,
      timeLimit: this.timeLimit,
      revision: this.revision,
    };
  }

  restore(snap) {
    this.enemy = snap.enemy;
    this.skills = snap.skills;
    this.timeLimit = snap.timeLimit;
    this.revision = snap.revision;
    this.deleted = false;
  }
}

class Store {
  constructor() {
    this.items = new Map();
    this.totalCreated = 0;
  }

  reset() {
    this.items = new Map();
    this.totalCreated = 0;
  }

  add(quest) {
    this.items.set(quest.qid, quest);
    this.totalCreated += 1;
  }

  find(qid) {
    if (!this.items.has(qid)) {
      return null;
    }
    return this.items.get(qid);
  }

  findActive(qid) {
    const quest = this.find(qid);
    if (quest === null || quest.deleted) {
      return null;
    }
    return quest;
  }

  active() {
    const result = [];
    for (const quest of this.items.values()) {
      if (!quest.deleted) {
        result.push(quest);
      }
    }
    return result;
  }

  markDeleted(qid, flag) {
    const quest = this.find(qid);
    if (quest === null) {
      return false;
    }
    quest.deleted = flag;
    return true;
  }

  drop(qid) {
    if (this.items.has(qid)) {
      this.items.delete(qid);
      return true;
    }
    return false;
  }

  size() {
    return this.items.size;
  }
}

module.exports = { Quest, Store };
