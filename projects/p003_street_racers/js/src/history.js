"use strict";

const MAX_HISTORY = 128;

class History {
  constructor() {
    this.stack = [];
  }

  size() {
    return this.stack.length;
  }

  clear() {
    this.stack = [];
  }

  record(race) {
    this.stack.push(race.snapshot());
    if (this.stack.length > MAX_HISTORY) {
      this.stack.shift();
    }
  }

  discard() {
    if (this.stack.length > 0) {
      this.stack.pop();
    }
  }

  undo(race, count) {
    let popped = 0;
    while (popped < count && this.stack.length > 0) {
      const state = this.stack.pop();
      race.restore(state);
      popped += 1;
    }
    return popped;
  }
}

function handle_undo(race, hist, parts) {
  if (!race.initialized) {
    return { lines: [], err: "ERR STATE" };
  }
  if (parts.length !== 2) {
    return { lines: [], err: "ERR ARG" };
  }
  const text = parts[1];
  if (!text || text.length > 4) {
    return { lines: [], err: "ERR ARG" };
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return { lines: [], err: "ERR ARG" };
    }
  }
  const count = Number(text);
  if (count < 1 || count > 100) {
    return { lines: [], err: "ERR ARG" };
  }
  const popped = hist.undo(race, count);
  return { lines: [`OK UNDO ${popped} ${race.cars.length}`], err: null };
}

module.exports = { History, handle_undo };
