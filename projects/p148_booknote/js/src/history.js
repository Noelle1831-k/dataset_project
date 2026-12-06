"use strict";

const storeModule = require("./store");

const ACT_BOOK = 0;
const ACT_NOTE = 1;
const ACT_REVISE = 2;
const ACT_DEL = 3;

class Action {
  constructor(kind) {
    this.kind = kind;
    this.book = null;
    this.note = null;
    this.oldWords = 0;
    this.oldTag = "";
  }
}

function push(store, action) {
  if (store.history.length >= storeModule.MAX_HISTORY) {
    store.history.shift();
  }
  store.history.push(action);
}

function recordBook(store, book) {
  const action = new Action(ACT_BOOK);
  action.book = book;
  push(store, action);
}

function recordNote(store, note) {
  const action = new Action(ACT_NOTE);
  action.note = note;
  push(store, action);
}

function recordRevise(store, note, oldWords, oldTag) {
  const action = new Action(ACT_REVISE);
  action.note = note;
  action.oldWords = oldWords;
  action.oldTag = oldTag;
  push(store, action);
}

function recordDel(store, note) {
  const action = new Action(ACT_DEL);
  action.note = note.copy();
  push(store, action);
}

function applyInverse(store, action) {
  if (action.kind === ACT_BOOK) {
    const bid = action.book.bid;
    const doomed = [];
    for (let i = 0; i < store.noteOrder.length; i += 1) {
      const note = store.notes.get(store.noteOrder[i]);
      if (note.bid === bid) {
        doomed.push(note);
      }
    }
    for (let i = 0; i < doomed.length; i += 1) {
      store.dropNote(doomed[i].nid);
    }
    store.dropBook(bid);
    const kept = [];
    for (let i = 0; i < store.history.length; i += 1) {
      const item = store.history[i];
      if (item.book !== null && item.book.bid === bid) {
        continue;
      }
      if (item.note !== null && item.note.bid === bid) {
        continue;
      }
      kept.push(item);
    }
    store.history = kept;
  } else if (action.kind === ACT_NOTE) {
    store.dropNote(action.note.nid);
  } else if (action.kind === ACT_REVISE) {
    const live = store.getNote(action.note.nid);
    if (live !== undefined) {
      live.words = action.oldWords;
      live.tag = action.oldTag;
    }
  } else if (action.kind === ACT_DEL) {
    if (store.getNote(action.note.nid) === undefined && store.noteCount() < storeModule.MAX_NOTES) {
      store.addNote(action.note.copy());
    }
  }
}

function undo(store, k) {
  const target = Math.min(k, store.history.length);
  let steps = 0;
  while (steps < target && store.history.length > 0) {
    const action = store.history.pop();
    applyInverse(store, action);
    steps += 1;
  }
  return steps;
}

function depth(store) {
  return store.history.length;
}

module.exports = {
  ACT_BOOK,
  ACT_NOTE,
  ACT_REVISE,
  ACT_DEL,
  Action,
  recordBook,
  recordNote,
  recordRevise,
  recordDel,
  undo,
  depth,
};
