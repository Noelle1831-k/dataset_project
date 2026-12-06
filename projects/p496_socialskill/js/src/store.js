"use strict";

const SKILL_COUNT = 4;

function newSkillSlot() {
  return { attempts: 0, points: 0, scoreSum: 0 };
}

class User {
  constructor(uid, level) {
    this.uid = uid;
    this.level = level;
    this.attempts = 0;
    this.points = 0;
    this.scoreSum = 0;
    this.best = 0;
    this.goal = 0;
    this.skills = [];
    for (let i = 0; i < SKILL_COUNT; i++) {
      this.skills.push(newSkillSlot());
    }
  }
}

class Exercise {
  constructor(eid, skill, difficulty) {
    this.eid = eid;
    this.skill = skill;
    this.difficulty = difficulty;
    this.base = difficulty * 10;
  }
}

class LogRecord {
  constructor(uid, eid, skill, score, awarded) {
    this.uid = uid;
    this.eid = eid;
    this.skill = skill;
    this.score = score;
    this.awarded = awarded;
  }
}

class State {
  constructor() {
    this.users = [];
    this.exercises = [];
    this.logs = [];
  }

  findUser(uid) {
    for (let i = 0; i < this.users.length; i++) {
      if (this.users[i].uid === uid) {
        return this.users[i];
      }
    }
    return null;
  }

  findExercise(eid) {
    for (let i = 0; i < this.exercises.length; i++) {
      if (this.exercises[i].eid === eid) {
        return this.exercises[i];
      }
    }
    return null;
  }

  addUser(uid, level) {
    const user = new User(uid, level);
    this.users.push(user);
    return user;
  }

  addExercise(eid, skill, difficulty) {
    const ex = new Exercise(eid, skill, difficulty);
    this.exercises.push(ex);
    return ex;
  }

  dropLastUser() {
    if (this.users.length === 0) {
      return null;
    }
    return this.users.pop();
  }

  dropLastExercise() {
    if (this.exercises.length === 0) {
      return null;
    }
    return this.exercises.pop();
  }

  appendLog(record) {
    this.logs.push(record);
  }

  dropLastLog() {
    if (this.logs.length === 0) {
      return null;
    }
    return this.logs.pop();
  }

  recomputeBest(uid) {
    let best = 0;
    for (let i = 0; i < this.logs.length; i++) {
      const rec = this.logs[i];
      if (rec.uid === uid && rec.score > best) {
        best = rec.score;
      }
    }
    return best;
  }

  totalPoints() {
    let total = 0;
    for (let i = 0; i < this.users.length; i++) {
      total += this.users[i].points;
    }
    return total;
  }
}

module.exports = { SKILL_COUNT, newSkillSlot, User, Exercise, LogRecord, State };
