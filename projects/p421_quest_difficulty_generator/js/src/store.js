class Quest {
  constructor(qid, tier, enemy, skill, time) {
    this.qid = qid;
    this.tier = tier;
    this.enemy = enemy;
    this.skill = skill;
    this.time = time;
  }

  clone() {
    return new Quest(this.qid, this.tier, this.enemy, this.skill, this.time);
  }
}

class Store {
  constructor() {
    this.capacity = 100;
    this.quests = new Map();
  }

  reset(capacity) {
    this.capacity = capacity;
    this.quests = new Map();
  }

  count() {
    return this.quests.size;
  }

  has(qid) {
    return this.quests.has(qid);
  }

  get(qid) {
    return this.quests.get(qid);
  }

  put(quest) {
    if (!this.quests.has(quest.qid) && this.quests.size >= this.capacity) {
      return false;
    }
    this.quests.set(quest.qid, quest);
    return true;
  }

  remove(qid) {
    if (!this.quests.has(qid)) {
      return null;
    }
    const quest = this.quests.get(qid);
    this.quests.delete(qid);
    return quest;
  }

  values() {
    return Array.from(this.quests.values());
  }
}

module.exports = { Quest, Store };
