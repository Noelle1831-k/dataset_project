"use strict";

const ACTION_PLACE = "PLACE";
const ACTION_ROTATE = "ROTATE";
const ACTION_HINT = "HINT";

class History {
  constructor() {
    this.entries = [];
    this.totalRecords = 0;
    this.lastKind = "NONE";
  }

  clear() {
    this.entries = [];
    this.lastKind = "NONE";
  }

  size() {
    return this.entries.length;
  }

  recordPlace(pid, oldState) {
    this.entries.push({ kind: ACTION_PLACE, pid, payload: oldState });
    this.totalRecords += 1;
    this.lastKind = ACTION_PLACE;
  }

  recordRotate(pid, oldRot) {
    this.entries.push({ kind: ACTION_ROTATE, pid, payload: oldRot });
    this.totalRecords += 1;
    this.lastKind = ACTION_ROTATE;
  }

  recordHint(pid) {
    this.entries.push({ kind: ACTION_HINT, pid, payload: null });
    this.totalRecords += 1;
    this.lastKind = ACTION_HINT;
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  peek() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries[this.entries.length - 1];
  }

  replay(board, mutationsMod, count) {
    let reverted = 0;
    let remaining = count;
    while (remaining > 0) {
      const entry = this.pop();
      if (entry === null) {
        break;
      }
      if (entry.kind === ACTION_PLACE) {
        mutationsMod.reversePlace(board, entry.pid, entry.payload);
      } else if (entry.kind === ACTION_ROTATE) {
        mutationsMod.reverseRotate(board, entry.pid, entry.payload);
      } else if (entry.kind === ACTION_HINT) {
        // Hints are reversible no-ops but still consume undo budget.
      } else {
        continue;
      }
      reverted += 1;
      remaining -= 1;
    }
    return reverted;
  }
}

module.exports = { History, ACTION_PLACE, ACTION_ROTATE, ACTION_HINT };
