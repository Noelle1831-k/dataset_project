"use strict";

const HISTORY_LIMIT = 128;

class History {
  constructor() {
    this.frames = [];
  }

  clear() {
    this.frames = [];
  }

  record(snapshot) {
    if (this.frames.length >= HISTORY_LIMIT) {
      this.frames.shift();
    }
    this.frames.push(snapshot);
  }

  depth() {
    return this.frames.length;
  }

  undo(state) {
    if (this.frames.length === 0) {
      return "ERR E_UNDO";
    }
    const snapshot = this.frames.pop();
    state.restore(snapshot);
    return "OK undo day=" + state.day + " bookings=" + state.count();
  }

  lastDay() {
    if (this.frames.length === 0) {
      return -1;
    }
    return this.frames[this.frames.length - 1].day;
  }
}

module.exports = { History, HISTORY_LIMIT };
