"use strict";
// Factory for an id-indexed repository with detached snapshots.
const { cloneNote } = require("./domain");

function createRegistry() {
  const notes = new Map();
  let nextId = 1;
  let created = 0;
  let updated = 0;
  let removed = 0;

  function allocateId() {
    const noteId = nextId;
    nextId += 1;
    return noteId;
  }

  function add(note) {
    notes.set(note.id, cloneNote(note));
    created += 1;
  }

  function get(noteId) {
    return notes.get(noteId);
  }

  function replace(note) {
    notes.set(note.id, cloneNote(note));
    updated += 1;
  }

  function remove(noteId) {
    if (!notes.has(noteId)) return false;
    notes.delete(noteId);
    removed += 1;
    return true;
  }

  function allNotes() {
    return Array.from(notes.values()).sort((left, right) => left.id - right.id);
  }

  function snapshot() {
    const copy = {};
    for (const [key, note] of notes.entries()) copy[key] = cloneNote(note);
    return { notes: copy, nextId, created, updated, removed };
  }

  function restore(state) {
    notes.clear();
    for (const key of Object.keys(state.notes)) {
      const note = cloneNote(state.notes[key]);
      notes.set(note.id, note);
    }
    nextId = state.nextId;
    created = state.created;
    updated = state.updated;
    removed = state.removed;
  }

  return { allocateId, add, get, replace, remove, allNotes, snapshot, restore };
}

module.exports = { createRegistry };
