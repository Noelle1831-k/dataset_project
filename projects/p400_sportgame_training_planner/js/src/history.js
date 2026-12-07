"use strict";

const { ERR_NO_UNDO, ERR_NOTFOUND } = require("./parser");
const { ADD_KIND, UPDATE_KIND } = require("./mutations");
const { Item } = require("./store");

const MAX_DEPTH = 200;

class Action {
  constructor(kind, itemId, name, sets, reps, load) {
    this.kind = kind;
    this.itemId = itemId;
    this.name = name;
    this.sets = sets;
    this.reps = reps;
    this.load = load;
  }

  label() {
    if (this.kind === ADD_KIND) {
      return "ADD";
    }
    if (this.kind === UPDATE_KIND) {
      return "UPDATE";
    }
    return "DEL";
  }
}

class History {
  constructor() {
    this.entries = [];
  }

  clear() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  record(kind, itemId, name, sets, reps, load) {
    this.entries.push(new Action(kind, itemId, name, sets, reps, load));
    while (this.entries.length > MAX_DEPTH) {
      this.entries.shift();
    }
  }

  undo(store) {
    if (this.entries.length === 0) {
      return ERR_NO_UNDO;
    }
    const action = this.entries.pop();
    if (action.kind === ADD_KIND) {
      const pos = store.indexOf(action.itemId);
      if (pos < 0) {
        return ERR_NOTFOUND;
      }
      store.removeAt(pos);
      return "OK UNDO ADD " + action.itemId;
    }
    if (action.kind === UPDATE_KIND) {
      const item = store.find(action.itemId);
      if (item === null) {
        return ERR_NOTFOUND;
      }
      item.sets = action.sets;
      item.reps = action.reps;
      item.load = action.load;
      return "OK UNDO UPDATE " + action.itemId;
    }
    const restored = new Item(action.itemId, action.name, action.sets, action.reps, action.load);
    store.insert(restored);
    return "OK UNDO DEL " + action.itemId;
  }
}

module.exports = { MAX_DEPTH, Action, History };
