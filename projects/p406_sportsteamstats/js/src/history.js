"use strict";

const mutations = require("./mutations");

const MAX_HISTORY = 512;

class History {
  constructor(limit) {
    this.limit = limit === undefined ? MAX_HISTORY : limit;
    this.entries = [];
  }

  push(entry) {
    this.entries.push(entry);
    if (this.entries.length > this.limit) {
      this.entries = this.entries.slice(1);
    }
  }

  size() {
    return this.entries.length;
  }

  empty() {
    return this.entries.length === 0;
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  clear() {
    this.entries = [];
  }
}

function record(app, kind, before, extra) {
  const bonus = extra === undefined ? 0 : extra;
  app.history.push([kind, before.clone(), bonus]);
}

function rollback(app) {
  const entry = app.history.pop();
  if (entry === null) {
    mutations.fail("ERR EMPTY");
  }
  const kind = entry[0];
  const before = entry[1];
  const extra = entry[2];
  if (kind === "add") {
    app.store.remove(before.gid);
    return before.gid;
  }
  if (kind === "update") {
    app.store.replace(before);
    return before.gid;
  }
  if (kind === "delete") {
    app.store.insert(before);
    return before.gid;
  }
  if (kind === "goal") {
    const target = app.store.find(before.gid);
    if (target !== null) {
      target.goals -= extra;
      if (target.goals < 0) {
        target.goals = 0;
      }
    }
    return before.gid;
  }
  return 0;
}

function replay(app, entries) {
  let applied = 0;
  for (let i = 0; i < entries.length; i += 1) {
    const item = entries[i];
    const kind = item[0];
    const payload = item[1];
    if (kind === "add") {
      mutations.applyAdd(app, payload);
    } else if (kind === "delete") {
      app.store.remove(payload.gid);
    } else if (kind === "goal") {
      mutations.applyGoal(app, payload, item[2]);
    }
    applied += 1;
  }
  return applied;
}

function canonicalOrder(app) {
  const ids = [];
  const rows = app.store.allGames();
  for (let i = 0; i < rows.length; i += 1) {
    ids.push(rows[i].gid);
  }
  return ids;
}

module.exports = { History, record, rollback, replay, canonicalOrder };
