"use strict";

// Core note container and lookup helpers.

const MAX_NOTES = 512;
const MAX_TAGS = 4;

function newState() {
  return { notes: [] };
}

function findNote(state, noteId) {
  for (const note of state.notes) {
    if (note.id === noteId) {
      return note;
    }
  }
  return null;
}

function hasTag(note, tag) {
  for (const existing of note.tags) {
    if (existing === tag) {
      return true;
    }
  }
  return false;
}

function makeNote(noteId, notebook, score, tag) {
  return {
    id: noteId,
    notebook,
    score,
    tags: [tag],
    archived: false,
  };
}

function notesInNotebook(state, notebook) {
  const result = [];
  for (const note of state.notes) {
    if (note.notebook === notebook) {
      result.push(note);
    }
  }
  return result;
}

module.exports = {
  MAX_NOTES,
  MAX_TAGS,
  newState,
  findNote,
  hasTag,
  makeNote,
  notesInNotebook,
};
