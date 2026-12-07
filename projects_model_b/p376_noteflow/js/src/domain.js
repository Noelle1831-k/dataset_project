/* Domain entities, color policy, and stable error type. */
"use strict";

const COLORS = ["amber", "blue", "green", "rose", "slate", "violet"];
const SORT_FIELDS = ["id", "title", "words", "priority", "score", "out", "in"];
const MAX_WORDS = 100000;

class FlowError extends Error {
  constructor(code) {
    super(code);
    this.name = "FlowError";
    this.code = code;
  }
}

function createNote(ident, title, color, priority, words, sequence) {
  return { ident, title, color, priority, words, sequence, active: true };
}

function copyNote(note) {
  return {
    ident: note.ident,
    title: note.title,
    color: note.color,
    priority: note.priority,
    words: note.words,
    sequence: note.sequence,
    active: note.active,
  };
}

function makeNote(ident, title, color, priority, words, sequence) {
  if (!COLORS.includes(color)) throw new FlowError("BAD_VALUE");
  if (!Number.isInteger(priority) || priority < 1 || priority > 5) {
    throw new FlowError("BAD_VALUE");
  }
  if (!Number.isInteger(words) || words < 0 || words > MAX_WORDS) {
    throw new FlowError("BAD_VALUE");
  }
  return createNote(ident, title, color, priority, words, sequence);
}

function scoreNote(note, outgoing, incoming) {
  return note.words + 200 * note.priority + 25 * outgoing + 10 * incoming;
}

module.exports = { COLORS, SORT_FIELDS, MAX_WORDS, FlowError, makeNote, copyNote, scoreNote };
