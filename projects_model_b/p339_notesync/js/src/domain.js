/* Notebook entities, lifecycle constants and compact invariants. */
const { Fail, MAX_WORDS } = require("./lexer");

const ACTIVE = "active";
const DELETED = "deleted";
const SHORT_LIMIT = 100;
const LONG_LIMIT = 1000;
const MAX_COLLABORATORS = 8;

function sizePolicy(words) {
  if (words <= SHORT_LIMIT) return "small";
  if (words <= LONG_LIMIT) return "medium";
  return "large";
}

function createNote(noteId, owner, tag, words) {
  if (words < 0 || words > MAX_WORDS) throw new Fail("RANGE");
  return {
    noteId, owner, tag, words, version: 1,
    collaborators: [], status: ACTIVE,
  };
}

function isActive(note) {
  return note.status === ACTIVE;
}

function addCollaborator(note, actor) {
  if (note.collaborators.includes(actor)) throw new Fail("STATE");
  if (note.collaborators.length >= MAX_COLLABORATORS) throw new Fail("STATE");
  note.collaborators.push(actor);
}

function collaboratorsText(note) {
  if (note.collaborators.length === 0) return "-";
  return note.collaborators.slice().sort().join(",");
}

function assertNote(note) {
  if (note.version < 1 || note.words < 0 || note.words > MAX_WORDS ||
      note.collaborators.length > MAX_COLLABORATORS) {
    throw new Fail("STATE");
  }
  return note;
}

module.exports = { ACTIVE, DELETED, SHORT_LIMIT, LONG_LIMIT,
  MAX_COLLABORATORS, sizePolicy, createNote, isActive, addCollaborator,
  collaboratorsText, assertNote };
