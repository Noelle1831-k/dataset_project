"use strict";

const MAX_HISTORY = 256;

class Entry {
  constructor(action, quest) {
    this.action = action;
    this.quest = quest.clone();
  }
}

class UndoStack {
  constructor() {
    this.entries = [];
  }

  record(action, quest) {
    if (this.entries.length >= MAX_HISTORY) {
      this.entries.shift();
    }
    this.entries.push(new Entry(action, quest));
  }

  empty() {
    return this.entries.length === 0;
  }

  revert(roster) {
    if (this.entries.length === 0) {
      return null;
    }
    const entry = this.entries.pop();
    if (entry.action === "ADD") {
      roster.erase(entry.quest.qid);
    } else {
      roster.insert(entry.quest.clone());
    }
    return { action: entry.action, qid: entry.quest.qid };
  }
}

module.exports = { MAX_HISTORY, Entry, UndoStack };
