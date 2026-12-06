"use strict";

const { Entity } = require("./store");

class Action {
  constructor(kind, index, entity) {
    this.kind = kind;
    this.index = index;
    this.entity = entity.clone();
  }
}

class History {
  constructor() {
    this.stack = [];
  }

  recordAdd(ident) {
    const marker = new Entity(ident, "", "", 0, 0, "");
    this.stack.push(new Action("ADD", -1, marker));
  }

  recordUpdate(index, before) {
    this.stack.push(new Action("UPDATE", index, before));
  }

  recordDelete(index, before) {
    this.stack.push(new Action("DEL", index, before));
  }

  depth() {
    return this.stack.length;
  }

  undo(store) {
    if (this.stack.length === 0) {
      return null;
    }
    const action = this.stack.pop();
    if (action.kind === "ADD") {
      const index = store.findIndex(action.entity.id);
      if (index >= 0) {
        store.removeIndex(index);
      }
      return "ADD";
    }
    if (action.kind === "UPDATE") {
      const index = store.findIndex(action.entity.id);
      if (index >= 0) {
        store.replace(index, action.entity);
      } else {
        store.insertIndex(action.index, action.entity);
      }
      return "UPDATE";
    }
    store.insertIndex(action.index, action.entity);
    return "DEL";
  }
}

module.exports = { Action, History };
