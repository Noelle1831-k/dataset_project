"use strict";

class Action {
  constructor(seq, kind, entity, before) {
    this.seq = seq;
    this.kind = kind;
    this.entity = entity;
    this.before = before || null;
  }
}

class History {
  constructor() {
    this.actions = [];
    this.nextSeq = 1;
  }

  record(kind, entity, before) {
    const action = new Action(this.nextSeq, kind, entity, before || null);
    this.nextSeq += 1;
    this.actions.push(action);
    return action;
  }

  undo(store) {
    if (this.actions.length === 0) {
      return null;
    }
    const action = this.actions.pop();
    if (action.kind === "ADD") {
      store.deleteCondition(action.entity);
    } else if (action.kind === "UPDATE" || action.kind === "DEL") {
      store.putCondition(action.before.clone());
    } else if (action.kind === "ANALYZE") {
      store.removeCase(action.entity);
    }
    return action;
  }

  recent(limit) {
    let count = limit;
    if (count > this.actions.length) {
      count = this.actions.length;
    }
    const result = [];
    let index = this.actions.length - 1;
    while (index >= this.actions.length - count) {
      result.push(this.actions[index]);
      index -= 1;
    }
    return result;
  }
}

module.exports = { Action, History };
