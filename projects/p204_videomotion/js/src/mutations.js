"use strict";

const { Event } = require("./store");

class Mutations {
  constructor(store, history) {
    this.store = store;
    this.history = history;
  }

  add(ident, start, end, score) {
    if (this.store.contains(ident)) {
      return false;
    }
    const event = new Event(ident, start, end, score);
    this.store.addEvent(event);
    this.history.recordAdd(event);
    return true;
  }

  update(ident, start, end, score) {
    const oldEvent = this.store.get(ident);
    if (oldEvent === undefined) {
      return false;
    }
    const event = new Event(ident, start, end, score);
    this.store.replaceEvent(event);
    this.history.recordUpdate(oldEvent, event);
    return true;
  }

  delete(ident) {
    const event = this.store.get(ident);
    if (event === undefined) {
      return false;
    }
    this.store.removeEvent(ident);
    this.history.recordDelete(event);
    return true;
  }

  undo() {
    return this.history.undo(this.store);
  }
}

module.exports = { Mutations };
