"use strict";

const MAX_LOGGED = 100000;

class Session {
  constructor(sid, skill, minutes, priority, logged) {
    this.sid = sid;
    this.skill = skill;
    this.minutes = minutes;
    this.priority = priority;
    this.logged = logged === undefined ? 0 : logged;
  }

  snapshot() {
    return {
      sid: this.sid,
      skill: this.skill,
      minutes: this.minutes,
      priority: this.priority,
      logged: this.logged,
    };
  }
}

function buildSession(payload) {
  return new Session(payload.sid, payload.skill, payload.minutes, payload.priority, 0);
}

function rebuildSession(record) {
  return new Session(
    record.sid,
    record.skill,
    record.minutes,
    record.priority,
    record.logged
  );
}

class Store {
  constructor() {
    this.sessions = new Map();
  }

  has(sid) {
    return this.sessions.has(sid);
  }

  get(sid) {
    return this.sessions.get(sid);
  }

  put(session) {
    this.sessions.set(session.sid, session);
  }

  drop(sid) {
    this.sessions.delete(sid);
  }

  count() {
    return this.sessions.size;
  }

  ordered() {
    const keys = Array.from(this.sessions.keys()).sort();
    const found = [];
    for (const key of keys) {
      found.push(this.sessions.get(key));
    }
    return found;
  }

  forSkill(skill) {
    const found = [];
    for (const session of this.ordered()) {
      if (session.skill === skill) {
        found.push(session);
      }
    }
    return found;
  }

  targetTotal() {
    let total = 0;
    for (const session of this.ordered()) {
      total += session.minutes;
    }
    return total;
  }

  loggedTotal() {
    let total = 0;
    for (const session of this.ordered()) {
      total += session.logged;
    }
    return total;
  }

  priorityTotal() {
    let total = 0;
    for (const session of this.ordered()) {
      total += session.priority;
    }
    return total;
  }

  minutesHistogram() {
    const values = [];
    for (const session of this.ordered()) {
      values.push(session.minutes);
    }
    return values.sort((a, b) => a - b);
  }
}

module.exports = { MAX_LOGGED, Session, buildSession, rebuildSession, Store };
