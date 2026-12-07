"use strict";

const KIND_BOOK = "BOOK";
const KIND_ADD = "ADD";
const KIND_EDIT = "EDIT";
const KIND_DEL = "DEL";

function record(vault, kind, nid, bid, oldPrio, oldRev, oldBody) {
  const entry = {
    kind: kind,
    nid: nid === undefined ? "" : nid,
    bid: bid === undefined ? "" : bid,
    oldPrio: oldPrio === undefined ? 0 : oldPrio,
    oldRev: oldRev === undefined ? 0 : oldRev,
    oldBody: oldBody === undefined ? "" : oldBody,
  };
  vault.undoStack.push(entry);
}

function depth(vault) {
  return vault.undoStack.length;
}

function prune(vault) {
  const keep = [];
  for (const entry of vault.undoStack) {
    if (entry.kind === KIND_BOOK) {
      keep.push(entry);
      continue;
    }
    if (vault.notes.has(entry.nid)) {
      keep.push(entry);
    }
  }
  vault.undoStack = keep;
}

function undoLast(vault) {
  if (vault.undoStack.length === 0) {
    return "ERR NOTHING_TO_UNDO";
  }
  const entry = vault.undoStack.pop();
  if (entry.kind === KIND_BOOK) {
    const removed = vault.dropBook(entry.bid);
    prune(vault);
    return "OK UNDO BOOK " + entry.bid + " " + removed;
  }
  if (entry.kind === KIND_ADD) {
    vault.notes.delete(entry.nid);
    prune(vault);
    return "OK UNDO ADD " + entry.nid;
  }
  const note = vault.notes.get(entry.nid);
  if (note === undefined) {
    prune(vault);
    return "ERR NO_NOTE";
  }
  if (entry.kind === KIND_EDIT) {
    note.prio = entry.oldPrio;
    note.rev = entry.oldRev;
    note.body = entry.oldBody;
    return "OK UNDO EDIT " + note.nid + " " + note.rev;
  }
  note.deleted = false;
  return "OK UNDO DEL " + note.nid;
}

module.exports = { KIND_BOOK, KIND_ADD, KIND_EDIT, KIND_DEL, record, depth, prune, undoLast };
