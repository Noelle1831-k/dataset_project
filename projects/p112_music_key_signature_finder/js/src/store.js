"use strict";

class Session {
  constructor(ident, notes) {
    this.ident = ident;
    this.notes = notes.slice();
  }

  replace(notes) {
    this.notes = notes.slice();
  }

  size() {
    return this.notes.length;
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }

  count() {
    return this.items.size;
  }

  has(ident) {
    return this.items.has(ident);
  }

  get(ident) {
    return this.items.get(ident);
  }

  insert(ident, notes) {
    if (this.items.has(ident)) {
      return false;
    }
    this.items.set(ident, new Session(ident, notes));
    return true;
  }

  update(ident, notes) {
    const session = this.items.get(ident);
    if (session === undefined) {
      return false;
    }
    session.replace(notes);
    return true;
  }

  remove(ident) {
    if (!this.items.has(ident)) {
      return null;
    }
    const old = this.items.get(ident);
    this.items.delete(ident);
    return old.notes;
  }

  ids() {
    return Array.from(this.items.keys()).sort((left, right) => left - right);
  }

  clear() {
    this.items.clear();
  }
}

module.exports = { Session, Store };
