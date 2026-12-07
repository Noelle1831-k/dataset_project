"use strict";

const MAX_SKILLS = 1000;
const MAX_HISTORY = 4096;

class Skill {
  constructor(skillId, name, attr, complexity, progression) {
    this.skillId = skillId;
    this.name = name;
    this.attr = attr;
    this.complexity = complexity;
    this.progression = progression;
  }
}

class Store {
  constructor() {
    this.skills = new Map();
    this.count = 0;
  }

  clear() {
    this.skills = new Map();
    this.count = 0;
  }

  find(skillId) {
    return this.skills.get(skillId);
  }

  get(skillId) {
    const record = this.skills.get(skillId);
    if (record === undefined) {
      return null;
    }
    return record;
  }

  has(skillId) {
    return this.skills.has(skillId);
  }

  insert(record) {
    if (this.count >= MAX_SKILLS) {
      return "CAP";
    }
    if (this.skills.has(record.skillId)) {
      return "DUP";
    }
    this.skills.set(record.skillId, record);
    this.count += 1;
    return "OK";
  }

  replace(record) {
    if (!this.skills.has(record.skillId)) {
      return false;
    }
    this.skills.set(record.skillId, record);
    return true;
  }

  remove(skillId) {
    if (!this.skills.has(skillId)) {
      return null;
    }
    const record = this.skills.get(skillId);
    this.skills.delete(skillId);
    this.count -= 1;
    return record;
  }

  values() {
    return Array.from(this.skills.values());
  }
}

module.exports = { MAX_SKILLS, MAX_HISTORY, Skill, Store };
