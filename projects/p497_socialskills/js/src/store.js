"use strict";

const { SKILL_COUNT } = require("./parser");

const BASE_SCORE = 200;
const SCORE_MIN = 0;
const SCORE_MAX = 1000;
const SCORE_READY = 400;
const HISTORY_LIMIT = 400;

class User {
  constructor(uid, name) {
    this.uid = uid;
    this.name = name;
    this.scores = [];
    this.goals = [];
    for (let col = 0; col < SKILL_COUNT; col += 1) {
      this.scores.push(BASE_SCORE);
      this.goals.push(0);
    }
    this.xp = 0;
    this.minutes = 0;
  }

  clone() {
    const copy = new User(this.uid, this.name);
    copy.scores = this.scores.slice();
    copy.goals = this.goals.slice();
    copy.xp = this.xp;
    copy.minutes = this.minutes;
    return copy;
  }

  totalScore() {
    let total = 0;
    for (const value of this.scores) {
      total += value;
    }
    return total;
  }
}

class Store {
  constructor() {
    this.users = [];
    this.index = new Map();
  }

  count() {
    return this.users.length;
  }

  find(uid) {
    if (this.index.has(uid)) {
      return this.index.get(uid);
    }
    return null;
  }

  insert(user) {
    if (this.index.has(user.uid)) {
      return false;
    }
    this.users.push(user);
    this.index.set(user.uid, user);
    return true;
  }

  drop(uid) {
    const user = this.find(uid);
    if (user === null) {
      return null;
    }
    this.index.delete(uid);
    const where = this.users.indexOf(user);
    if (where >= 0) {
      this.users.splice(where, 1);
    }
    return user;
  }

  restore(uid, snapshot) {
    this.drop(uid);
    if (snapshot !== null) {
      this.insert(snapshot);
    }
  }
}

module.exports = {
  User,
  Store,
  BASE_SCORE,
  SCORE_MIN,
  SCORE_MAX,
  SCORE_READY,
  HISTORY_LIMIT,
};
