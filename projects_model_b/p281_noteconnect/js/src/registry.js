"use strict";

function createRegistry() {
  let notes = new Map();

  function has(noteId) {
    return notes.has(noteId);
  }

  function get(noteId) {
    return notes.get(noteId);
  }

  function add(note) {
    notes.set(note.noteId, note);
    return note;
  }

  function remove(noteId) {
    if (!notes.has(noteId)) {
      return undefined;
    }
    const note = notes.get(noteId);
    notes.delete(noteId);
    return note;
  }

  function restore(snapshot) {
    notes = snapshot;
  }

  function count() {
    return notes.size;
  }

  function degree(noteId) {
    const note = notes.get(noteId);
    return note ? note.links.size : 0;
  }

  function neighbors(noteId) {
    const note = notes.get(noteId);
    return note ? Array.from(note.links).sort() : [];
  }

  function ids() {
    return Array.from(notes.keys()).sort();
  }

  function snapshotSource() {
    return notes;
  }

  return { has, get, add, remove, restore, count, degree, neighbors, ids, snapshotSource };
}

module.exports = { createRegistry };
