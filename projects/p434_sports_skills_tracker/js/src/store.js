"use strict";

const STATUS_NAMES = ["active", "paused", "done"];
const MAX_SKILLS = 1024;
const MAX_HISTORY = 1024;

class Skill {
  constructor(sid, name, category, difficulty, target) {
    this.sid = sid;
    this.name = name;
    this.category = category;
    this.difficulty = difficulty;
    this.target = target;
    this.totalReps = 0;
    this.totalPoints = 0;
    this.best = 0;
    this.logCount = 0;
    this.status = 0;
  }

  clone() {
    const copy = new Skill(this.sid, this.name, this.category, this.difficulty, this.target);
    copy.totalReps = this.totalReps;
    copy.totalPoints = this.totalPoints;
    copy.best = this.best;
    copy.logCount = this.logCount;
    copy.status = this.status;
    return copy;
  }

  statusName() {
    if (this.status >= 0 && this.status < STATUS_NAMES.length) {
      return STATUS_NAMES[this.status];
    }
    return STATUS_NAMES[0];
  }
}

function progressOf(skill) {
  if (skill.target <= 0) {
    return 0;
  }
  const pct = Math.floor((skill.totalPoints * 100) / skill.target);
  if (pct > 100) {
    return 100;
  }
  return pct;
}

function statusIndex(token) {
  for (let i = 0; i < STATUS_NAMES.length; i += 1) {
    if (STATUS_NAMES[i] === token) {
      return i;
    }
  }
  return -1;
}

class Store {
  constructor() {
    this.skills = [];
    this.history = [];
  }

  count() {
    return this.skills.length;
  }

  findIndex(sid) {
    for (let i = 0; i < this.skills.length; i += 1) {
      if (this.skills[i].sid === sid) {
        return i;
      }
    }
    return -1;
  }

  get(sid) {
    const idx = this.findIndex(sid);
    if (idx < 0) {
      return null;
    }
    return this.skills[idx];
  }

  add(skill) {
    if (this.skills.length >= MAX_SKILLS) {
      return false;
    }
    this.skills.push(skill);
    return true;
  }

  removeAt(idx) {
    if (idx < 0 || idx >= this.skills.length) {
      return null;
    }
    const removed = this.skills.splice(idx, 1);
    return removed.length > 0 ? removed[0] : null;
  }

  sortedById() {
    const copy = this.skills.slice();
    copy.sort((left, right) => {
      if (left.sid < right.sid) {
        return -1;
      }
      if (left.sid > right.sid) {
        return 1;
      }
      return 0;
    });
    return copy;
  }
}

module.exports = { STATUS_NAMES, MAX_SKILLS, MAX_HISTORY, Skill, progressOf, statusIndex, Store };
