"use strict";

const MAX_SKILLS = 200;
const MAX_RANK = 5;

class Skill {
  constructor(skillId, name, cost, power, tier, reqLevel) {
    this.skillId = skillId;
    this.name = name;
    this.cost = cost;
    this.power = power;
    this.tier = tier;
    this.reqLevel = reqLevel;
    this.rank = 0;
  }

  score() {
    if (this.rank <= 0) {
      return 0;
    }
    return this.power * this.rank + (this.tier - 1) * 10 * this.rank;
  }

  clone() {
    const copy = new Skill(this.skillId, this.name, this.cost,
      this.power, this.tier, this.reqLevel);
    copy.rank = this.rank;
    return copy;
  }
}

class PlannerState {
  constructor() {
    this.level = 1;
    this.xp = 0;
    this.skillPoints = 0;
    this.skills = [];
  }

  reset(level, xp, skillPoints) {
    this.level = level;
    this.xp = xp;
    this.skillPoints = skillPoints;
    this.skills = [];
  }

  find(skillId) {
    for (const skill of this.skills) {
      if (skill.skillId === skillId) {
        return skill;
      }
    }
    return undefined;
  }

  learned() {
    return this.skills.filter((skill) => skill.rank > 0);
  }

  add(skill) {
    if (this.skills.length >= MAX_SKILLS) {
      return false;
    }
    this.skills.push(skill);
    return true;
  }

  clone() {
    const copy = new PlannerState();
    copy.level = this.level;
    copy.xp = this.xp;
    copy.skillPoints = this.skillPoints;
    copy.skills = this.skills.map((skill) => skill.clone());
    return copy;
  }

  restore(snapshot) {
    this.level = snapshot.level;
    this.xp = snapshot.xp;
    this.skillPoints = snapshot.skillPoints;
    this.skills = snapshot.skills.map((skill) => skill.clone());
  }

  learnedCount() {
    let count = 0;
    for (const skill of this.skills) {
      if (skill.rank > 0) {
        count += 1;
      }
    }
    return count;
  }
}

module.exports = { MAX_SKILLS, MAX_RANK, Skill, PlannerState };
