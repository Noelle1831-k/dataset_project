"use strict";

const { createNotebook, createNote } = require("./domain");

function createRegistry() {
  const notebooks = {};
  const notes = {};
  const names = {};
  let nextNb = 1;
  let nextNote = 1;
  let revision = 0;

  return {
    touch() {
      revision += 1;
      return revision;
    },
    revisionValue() {
      return revision;
    },
    nameTaken(name) {
      return Object.prototype.hasOwnProperty.call(names, name);
    },
    addNotebook(name, visibility) {
      const nb = createNotebook(nextNb, name, visibility);
      nextNb += 1;
      notebooks[nb.id] = nb;
      names[name] = nb.id;
      return nb;
    },
    notebook(id) {
      return notebooks[id];
    },
    addNote(nbId, title, tags, words, pinned) {
      const note = createNote(nextNote, nbId, title, tags, words, pinned, 1);
      nextNote += 1;
      notes[note.id] = note;
      notebooks[nbId].notes.push(note.id);
      return note;
    },
    note(id) {
      return notes[id];
    },
    notesIn(nbId) {
      const nb = notebooks[nbId];
      if (!nb) {
        return [];
      }
      const ids = nb.notes.slice().sort((left, right) => left - right);
      const rows = [];
      for (const id of ids) {
        if (notes[id] !== undefined) {
          rows.push(notes[id]);
        }
      }
      return rows;
    },
    liveNotes() {
      return Object.keys(notes)
        .map((key) => Number(key))
        .sort((left, right) => left - right)
        .map((id) => notes[id]);
    },
    deleteNote(id) {
      const note = notes[id];
      if (note === undefined) {
        return undefined;
      }
      delete notes[id];
      const nb = notebooks[note.nb];
      if (nb) {
        nb.notes = nb.notes.filter((entry) => entry !== id);
      }
      return note;
    },
    restoreNote(note) {
      notes[note.id] = note;
      const nb = notebooks[note.nb];
      if (nb && !nb.notes.includes(note.id)) {
        nb.notes.push(note.id);
        nb.notes.sort((left, right) => left - right);
      }
    },
    dropNotebook(id) {
      const nb = notebooks[id];
      if (!nb) {
        return;
      }
      for (const noteId of nb.notes.slice()) {
        delete notes[noteId];
      }
      delete notebooks[id];
      delete names[nb.name];
    },
  };
}

module.exports = { createRegistry };
