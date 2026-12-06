"use strict";

// State-changing note operations with validation and history recording.

const { pushHistory } = require("./history");
const { MAX_NOTES, MAX_TAGS, findNote, hasTag, makeNote } = require("./store");

function addNote(state, history, noteId, notebook, score, tag) {
  if (findNote(state, noteId) !== null) {
    return "DUP_ID";
  }
  if (state.notes.length >= MAX_NOTES) {
    return "FULL";
  }
  pushHistory(history, state);
  state.notes.push(makeNote(noteId, notebook, score, tag));
  return null;
}

function archiveNote(state, history, noteId) {
  const note = findNote(state, noteId);
  if (note === null) {
    return "NO_ID";
  }
  if (note.archived) {
    return "STATE";
  }
  pushHistory(history, state);
  note.archived = true;
  return null;
}

function restoreNote(state, history, noteId) {
  const note = findNote(state, noteId);
  if (note === null) {
    return "NO_ID";
  }
  if (!note.archived) {
    return "STATE";
  }
  pushHistory(history, state);
  note.archived = false;
  return null;
}

function addTag(state, history, noteId, tag) {
  const note = findNote(state, noteId);
  if (note === null) {
    return "NO_ID";
  }
  if (hasTag(note, tag)) {
    return "DUP_TAG";
  }
  if (note.tags.length >= MAX_TAGS) {
    return "TAG_LIMIT";
  }
  pushHistory(history, state);
  note.tags.push(tag);
  return null;
}

module.exports = { addNote, archiveNote, restoreNote, addTag };
