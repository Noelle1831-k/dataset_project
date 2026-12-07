"use strict";

const MAX_NOTEBOOKS = 50;
const MAX_NOTES = 1024;
const MAX_HISTORY = 1024;

class Notebook {
  constructor(nbId, name, capacity) {
    this.nbId = nbId;
    this.name = name;
    this.capacity = capacity;
    this.noteCount = 0;
  }
}

class Note {
  constructor(noteId, nbId, title, bodyLen, score, tags, synced) {
    this.noteId = noteId;
    this.nbId = nbId;
    this.title = title;
    this.bodyLen = bodyLen;
    this.score = score;
    this.tags = tags.slice();
    this.synced = synced;
    this.alive = true;
  }

  clone() {
    const copy = new Note(this.noteId, this.nbId, this.title, this.bodyLen,
      this.score, this.tags, this.synced);
    copy.alive = this.alive;
    return copy;
  }
}

class Store {
  constructor() {
    this.notebooks = new Map();
    this.notes = new Map();
    this.rev = 0;
  }

  addNotebook(notebook) {
    this.notebooks.set(notebook.nbId, notebook);
  }

  getNotebook(nbId) {
    const notebook = this.notebooks.get(nbId);
    return notebook === undefined ? null : notebook;
  }

  hasNote(noteId) {
    return this.notes.has(noteId);
  }

  getNote(noteId) {
    const note = this.notes.get(noteId);
    if (note === undefined || !note.alive) {
      return null;
    }
    return note;
  }

  addNote(note) {
    this.notes.set(note.noteId, note);
    const notebook = this.notebooks.get(note.nbId);
    notebook.noteCount += 1;
  }

  removeNote(noteId) {
    const note = this.notes.get(noteId);
    if (note === undefined || !note.alive) {
      return null;
    }
    note.alive = false;
    const notebook = this.notebooks.get(note.nbId);
    notebook.noteCount -= 1;
    return note;
  }

  restoreNote(note) {
    note.alive = true;
    this.notes.set(note.noteId, note);
    const notebook = this.notebooks.get(note.nbId);
    notebook.noteCount += 1;
  }

  restoreFields(note, snap) {
    note.bodyLen = snap.bodyLen;
    note.score = snap.score;
    note.tags = snap.tags.slice();
    note.synced = snap.synced;
  }

  aliveNotes() {
    const result = [];
    for (const note of this.notes.values()) {
      if (note.alive) {
        result.push(note);
      }
    }
    return result;
  }

  notesIn(nbId) {
    const result = [];
    for (const note of this.aliveNotes()) {
      if (note.nbId === nbId) {
        result.push(note);
      }
    }
    return result;
  }

  totalBytes() {
    let total = 0;
    for (const note of this.aliveNotes()) {
      total += note.bodyLen;
    }
    return total;
  }
}

module.exports = { MAX_NOTEBOOKS, MAX_NOTES, MAX_HISTORY, Notebook, Note, Store };
