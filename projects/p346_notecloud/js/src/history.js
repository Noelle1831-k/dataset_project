"use strict";

const storeModule = require("./store");

const KIND_CREATE = 0;
const KIND_EDIT = 1;
const KIND_DELETE = 2;

class History {
  constructor() {
    this.records = [];
    this.limit = storeModule.MAX_HISTORY;
  }

  isFull() {
    return this.records.length >= this.limit;
  }

  depth() {
    return this.records.length;
  }

  pushCreate(note) {
    if (this.isFull()) {
      return false;
    }
    this.records.push({ kind: KIND_CREATE, snap: note.clone() });
    return true;
  }

  pushEdit(before) {
    if (this.isFull()) {
      return false;
    }
    this.records.push({ kind: KIND_EDIT, snap: before });
    return true;
  }

  pushDelete(before) {
    if (this.isFull()) {
      return false;
    }
    this.records.push({ kind: KIND_DELETE, snap: before });
    return true;
  }

  undo(count, state) {
    if (count <= 0 || count > this.records.length) {
      return false;
    }
    for (let step = 0; step < count; step += 1) {
      const record = this.records.pop();
      const snap = record.snap;
      if (record.kind === KIND_CREATE) {
        state.removeNote(snap.noteId);
      } else if (record.kind === KIND_EDIT) {
        const current = state.getNote(snap.noteId);
        if (current !== null) {
          state.restoreFields(current, snap);
        }
      } else {
        state.restoreNote(snap.clone());
      }
      state.rev += 1;
    }
    return true;
  }
}

module.exports = { History, KIND_CREATE, KIND_EDIT, KIND_DELETE };
