"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function cmdNb(state, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const nbId = args[0];
  const name = args[1];
  const capacity = parser.parseInteger(args[2], 1, 200);
  if (!parser.isIdent(nbId) || !parser.isIdent(name, parser.MAX_TITLE_LEN) || capacity === null) {
    return ["ERR ARG"];
  }
  if (state.getNotebook(nbId) !== null) {
    return ["ERR DUP"];
  }
  if (state.notebooks.size >= storeModule.MAX_NOTEBOOKS) {
    return ["ERR CAP"];
  }
  state.addNotebook(new storeModule.Notebook(nbId, name, capacity));
  state.rev += 1;
  return ["OK NB " + nbId + " " + capacity];
}

function cmdNote(state, history, args) {
  if (args.length !== 6) {
    return ["ERR SYNTAX"];
  }
  const nbId = args[0];
  const noteId = args[1];
  const title = args[2];
  const bodyLen = parser.parseInteger(args[3], 0, 100000);
  const score = parser.parseInteger(args[4], 0, 1000);
  const tags = parser.parseTags(args[5]);
  if (!parser.isIdent(noteId) || !parser.isIdent(title, parser.MAX_TITLE_LEN)) {
    return ["ERR ARG"];
  }
  if (bodyLen === null || score === null || tags === null) {
    return ["ERR ARG"];
  }
  const notebook = state.getNotebook(nbId);
  if (notebook === null) {
    return ["ERR NOENT"];
  }
  if (state.hasNote(noteId)) {
    return ["ERR DUP"];
  }
  if (notebook.noteCount >= notebook.capacity) {
    return ["ERR CAP"];
  }
  if (history.isFull()) {
    return ["ERR CAP"];
  }
  const note = new storeModule.Note(noteId, nbId, title, bodyLen, score, tags, false);
  state.addNote(note);
  history.pushCreate(note.clone());
  state.rev += 1;
  return ["OK NOTE " + noteId + " " + nbId + " " + notebook.noteCount];
}

function cmdEdit(state, history, args) {
  if (args.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const noteId = args[0];
  const bodyLen = parser.parseInteger(args[1], 0, 100000);
  const score = parser.parseInteger(args[2], 0, 1000);
  const tags = parser.parseTags(args[3]);
  if (!parser.isIdent(noteId)) {
    return ["ERR ARG"];
  }
  if (bodyLen === null || score === null || tags === null) {
    return ["ERR ARG"];
  }
  const note = state.getNote(noteId);
  if (note === null) {
    return ["ERR NOENT"];
  }
  if (history.isFull()) {
    return ["ERR CAP"];
  }
  const before = note.clone();
  note.bodyLen = bodyLen;
  note.score = score;
  note.tags = tags;
  note.synced = false;
  history.pushEdit(before);
  state.rev += 1;
  return ["OK EDIT " + noteId + " " + bodyLen + " " + score + " " + tags.length];
}

function cmdDel(state, history, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const noteId = args[0];
  if (!parser.isIdent(noteId)) {
    return ["ERR ARG"];
  }
  const note = state.getNote(noteId);
  if (note === null) {
    return ["ERR NOENT"];
  }
  if (history.isFull()) {
    return ["ERR CAP"];
  }
  const notebook = state.getNotebook(note.nbId);
  const before = note.clone();
  state.removeNote(noteId);
  history.pushDelete(before);
  state.rev += 1;
  return ["OK DEL " + noteId + " " + notebook.noteCount];
}

function cmdUndo(state, history, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const count = parser.parseInteger(args[0], 1, 1000);
  if (count === null) {
    return ["ERR ARG"];
  }
  if (count > history.depth()) {
    return ["ERR UNDO"];
  }
  history.undo(count, state);
  return ["OK UNDO " + count + " " + state.rev];
}

function cmdSync(state, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  let dirty = 0;
  const notes = state.aliveNotes();
  for (const note of notes) {
    if (!note.synced) {
      dirty += 1;
      note.synced = true;
    }
  }
  state.rev += 1;
  return ["SYNC rev=" + state.rev + " dirty=" + dirty + " bytes=" + state.totalBytes()
    + " notes=" + notes.length];
}

module.exports = { cmdNb, cmdNote, cmdEdit, cmdDel, cmdUndo, cmdSync };
