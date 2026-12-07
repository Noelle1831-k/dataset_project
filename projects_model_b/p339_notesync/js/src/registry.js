/* Indexed entity repository with aggregate active counters. */
const { Fail } = require("./lexer");
const { isActive } = require("./domain");

function createRegistry() {
  const notes = new Map();
  const owners = new Map();
  const tags = new Map();

  function attach(note) {
    if (!owners.has(note.owner)) owners.set(note.owner, new Set());
    if (!tags.has(note.tag)) tags.set(note.tag, new Set());
    owners.get(note.owner).add(note.noteId);
    tags.get(note.tag).add(note.noteId);
  }

  function detach(note) {
    const ownerSet = owners.get(note.owner);
    const tagSet = tags.get(note.tag);
    if (ownerSet) ownerSet.delete(note.noteId);
    if (tagSet) tagSet.delete(note.noteId);
  }

  let active = 0;
  let deleted = 0;
  let totalWords = 0;

  function add(note) {
    if (notes.has(note.noteId)) throw new Fail("EXISTS");
    notes.set(note.noteId, note);
    attach(note);
    active += 1;
    totalWords += note.words;
  }

  function lookup(noteId, includeDeleted = false) {
    const note = notes.get(noteId);
    if (!note || (!includeDeleted && !isActive(note))) throw new Fail("NOT_FOUND");
    return note;
  }

  function contains(noteId) {
    return notes.has(noteId);
  }

  function tombstone(note) {
    detach(note);
    note.status = "deleted";
    active -= 1;
    deleted += 1;
    totalWords -= note.words;
  }

  function revive(note) {
    attach(note);
    note.status = "active";
    active += 1;
    deleted -= 1;
    totalWords += note.words;
  }

  function setContent(note, words, tag, owner) {
    if (tag !== note.tag || owner !== note.owner) {
      detach(note);
      note.tag = tag;
      note.owner = owner;
      attach(note);
    }
    totalWords += words - note.words;
    note.words = words;
  }

  function activeNotes() {
    return Array.from(notes.keys()).sort().map((key) => notes.get(key))
      .filter((note) => isActive(note));
  }

  function ownerNotes(owner) {
    const keys = Array.from(owners.get(owner) || []).sort();
    return keys.map((key) => notes.get(key)).filter((note) => isActive(note));
  }

  function counters() {
    return { active, deleted,
      owners: Array.from(owners.values()).filter((value) => value.size > 0).length,
      words: totalWords };
  }

  return { add, lookup, contains, tombstone, revive, setContent,
    activeNotes, ownerNotes, counters };
}

module.exports = { createRegistry };
