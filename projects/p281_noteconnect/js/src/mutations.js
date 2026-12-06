"use strict";

const { Action } = require("./history");

function addNote(store, history, id, title, tag, score) {
  if (store.find(id) !== undefined) {
    return [false, "ERR EXISTS"];
  }
  if (!store.addNote(id, title, tag, score)) {
    return [false, "ERR FULL"];
  }
  history.push(new Action("ADD", id));
  return [true, `OK ADD ${id}`];
}

function updateNote(store, history, id, title, tag, score) {
  const note = store.find(id);
  if (note === undefined) {
    return [false, "ERR NOT_FOUND"];
  }
  history.push(new Action("UPDATE", id, note.title, note.tag, note.score));
  note.title = title;
  note.tag = tag;
  note.score = score;
  return [true, `OK UPDATE ${id}`];
}

function deleteNote(store, history, id) {
  const note = store.find(id);
  if (note === undefined) {
    return [false, "ERR NOT_FOUND"];
  }
  const removed = store.removeNote(id);
  history.push(new Action("DELETE", id, note.title, note.tag, note.score, 0, 0, removed));
  return [true, `OK DELETE ${id} ${removed.length}`];
}

function linkNotes(store, history, first, second) {
  if (store.find(first) === undefined || store.find(second) === undefined) {
    return [false, "ERR NOT_FOUND"];
  }
  if (first === second) {
    return [false, "ERR SELF"];
  }
  if (store.hasLink(first, second)) {
    return [false, "ERR LINK_EXISTS"];
  }
  if (!store.addLink(first, second)) {
    return [false, "ERR FULL"];
  }
  history.push(new Action("LINK", 0, "", "", 0, first, second));
  return [true, `OK LINK ${first} ${second}`];
}

function unlinkNotes(store, history, first, second) {
  if (store.find(first) === undefined || store.find(second) === undefined) {
    return [false, "ERR NOT_FOUND"];
  }
  if (first === second) {
    return [false, "ERR SELF"];
  }
  if (!store.hasLink(first, second)) {
    return [false, "ERR NO_LINK"];
  }
  if (!store.removeLink(first, second)) {
    return [false, "ERR NO_LINK"];
  }
  history.push(new Action("UNLINK", 0, "", "", 0, first, second));
  return [true, `OK UNLINK ${first} ${second}`];
}

function undo(store, history) {
  const action = history.pop();
  if (action === null) {
    return [false, "ERR EMPTY_HISTORY"];
  }
  if (action.kind === "ADD") {
    store.removeNote(action.id);
    return [true, `OK UNDO ADD ${action.id}`];
  }
  if (action.kind === "UPDATE") {
    const note = store.find(action.id);
    if (note !== undefined) {
      note.title = action.title;
      note.tag = action.tag;
      note.score = action.score;
    }
    return [true, `OK UNDO UPDATE ${action.id}`];
  }
  if (action.kind === "DELETE") {
    store.addNote(action.id, action.title, action.tag, action.score);
    for (const neighbor of action.neighbors) {
      store.addLink(action.id, neighbor);
    }
    return [true, `OK UNDO DELETE ${action.id}`];
  }
  if (action.kind === "LINK") {
    store.removeLink(action.a, action.b);
    return [true, `OK UNDO LINK ${action.a} ${action.b}`];
  }
  store.addLink(action.a, action.b);
  return [true, `OK UNDO UNLINK ${action.a} ${action.b}`];
}

module.exports = { addNote, updateNote, deleteNote, linkNotes, unlinkNotes, undo };
