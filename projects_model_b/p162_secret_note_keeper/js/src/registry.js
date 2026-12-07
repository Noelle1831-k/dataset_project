"use strict";

function createRegistry() {
  const notes = new Map();
  const usedIds = new Set();
  const notebooks = new Map();

  function adjustNotebook(name, delta) {
    const current = notebooks.get(name) || 0;
    const next = current + delta;
    if (next <= 0) {
      notebooks.delete(name);
    } else {
      notebooks.set(name, next);
    }
  }

  function add(note) {
    if (usedIds.has(note.id)) {
      return false;
    }
    notes.set(note.id, note);
    usedIds.add(note.id);
    adjustNotebook(note.notebook, 1);
    return true;
  }

  function restore(note) {
    if (notes.has(note.id)) {
      return false;
    }
    notes.set(note.id, note);
    usedIds.add(note.id);
    adjustNotebook(note.notebook, 1);
    return true;
  }

  function replace(note) {
    if (!notes.has(note.id)) {
      return false;
    }
    notes.set(note.id, note);
    return true;
  }

  function get(noteId) {
    return notes.get(noteId);
  }

  function contains(noteId) {
    return notes.has(noteId);
  }

  function wasUsed(noteId) {
    return usedIds.has(noteId);
  }

  function remove(noteId) {
    const note = notes.get(noteId);
    if (note === undefined) {
      return undefined;
    }
    notes.delete(noteId);
    adjustNotebook(note.notebook, -1);
    return note;
  }

  function size() {
    return notes.size;
  }

  function allNotes() {
    const keys = Array.from(notes.keys()).sort((left, right) => left - right);
    return keys.map((key) => notes.get(key));
  }

  function notebookCount(name) {
    return notebooks.get(name) || 0;
  }

  return { add, restore, replace, get, contains, wasUsed, remove, size,
    allNotes, notebookCount };
}

module.exports = { createRegistry };
