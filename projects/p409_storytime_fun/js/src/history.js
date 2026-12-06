"use strict";

const MAX_DEPTH = 50;


class History {
  constructor() {
    this.stack = [];
  }

  push(state) {
    this.stack.push(JSON.parse(JSON.stringify(state)));
    if (this.stack.length > MAX_DEPTH) {
      this.stack.shift();
    }
  }

  undo(state) {
    if (this.stack.length === 0) {
      return null;
    }
    const snapshot = this.stack.pop();
    state.stories = snapshot.stories;
    return this.stack.length;
  }

  depth() {
    return this.stack.length;
  }

  clear() {
    this.stack = [];
  }
}

module.exports = { History, MAX_DEPTH };
