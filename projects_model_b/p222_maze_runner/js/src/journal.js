"use strict";

const MOVE_KIND = "move";
const COLLECT_KIND = "collect";

function createJournal() {
  return {
    events: [],

    clear() {
      this.events = [];
    },

    size() {
      return this.events.length;
    },

    recordMove(row, col, steps, finished) {
      this.events.push({ kind: MOVE_KIND, row, col, steps, finished });
    },

    recordCollect(row, col, stars, distance) {
      this.events.push({ kind: COLLECT_KIND, row, col, stars, distance });
    },

    popLast() {
      if (this.events.length === 0) {
        return null;
      }
      return this.events.pop();
    },

    peekKinds(count) {
      if (count <= 0 || count > this.events.length) {
        return [];
      }
      return this.events.slice(-count).map((entry) => entry.kind);
    },
  };
}

module.exports = { MOVE_KIND, COLLECT_KIND, createJournal };
