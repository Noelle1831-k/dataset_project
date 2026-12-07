"use strict";

const MIN_SCORE = 0;
const MAX_SCORE = 100;
const ALERT_SCORE = 90;
const MAX_DEPTH = 8;
const MAX_TOP = 20;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createNote(noteId, title, tag, score) {
  if (!Number.isInteger(score) || score < MIN_SCORE || score > MAX_SCORE) {
    throw new DomainError("BAD_ARG");
  }
  return { noteId, title, tag, score, links: new Set() };
}

function linkNotes(notes, source, target) {
  const left = notes.get(source);
  const right = notes.get(target);
  if (!left || !right) {
    throw new DomainError("NOT_FOUND");
  }
  if (source === target) {
    throw new DomainError("BAD_ARG");
  }
  if (left.links.has(target)) {
    throw new DomainError("EXISTS");
  }
  left.links.add(target);
  right.links.add(source);
}

function unlinkAll(notes, noteId) {
  const note = notes.get(noteId);
  if (!note) {
    return;
  }
  for (const neighbor of note.links) {
    const other = notes.get(neighbor);
    if (other) {
      other.links.delete(noteId);
    }
  }
  note.links.clear();
}

function cloneNotes(notes) {
  const copy = new Map();
  for (const [noteId, note] of notes.entries()) {
    copy.set(noteId, {
      noteId: note.noteId,
      title: note.title,
      tag: note.tag,
      score: note.score,
      links: new Set(note.links),
    });
  }
  return copy;
}

function shouldAlert(score) {
  return score >= ALERT_SCORE;
}

module.exports = {
  MIN_SCORE,
  MAX_SCORE,
  ALERT_SCORE,
  MAX_DEPTH,
  MAX_TOP,
  DomainError,
  createNote,
  linkNotes,
  unlinkAll,
  cloneNotes,
  shouldAlert,
};
