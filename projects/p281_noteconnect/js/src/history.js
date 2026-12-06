"use strict";

const MAX_HISTORY = 4000;

class Action {
  constructor(kind, noteId = 0, title = "", tag = "", score = 0, a = 0, b = 0, neighbors = []) {
    this.kind = kind;
    this.id = noteId;
    this.title = title;
    this.tag = tag;
    this.score = score;
    this.a = a;
    this.b = b;
    this.neighbors = neighbors.slice();
  }
}

class History {
  constructor() {
    this.items = [];
  }

  push(action) {
    if (this.items.length >= MAX_HISTORY) {
      this.items.shift();
    }
    this.items.push(action);
  }

  pop() {
    if (this.items.length === 0) {
      return null;
    }
    return this.items.pop();
  }

  empty() {
    return this.items.length === 0;
  }
}

module.exports = { MAX_HISTORY, Action, History };
