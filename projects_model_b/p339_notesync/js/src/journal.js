/* Revision snapshots and append-only transaction audit events. */
const { Fail } = require("./lexer");
const MAX_REVISIONS = 1000000;

function createJournal() {
  const histories = new Map();
  const events = [];
  let serial = 0;

  function record(note, actor, action) {
    if (note.version > MAX_REVISIONS) throw new Fail("RANGE");
    const revision = Object.freeze({
      version: note.version,
      words: note.words,
      tag: note.tag,
      owner: note.owner,
      collaborators: note.collaborators.slice().sort(),
      actor,
      action,
    });
    if (!histories.has(note.noteId)) histories.set(note.noteId, []);
    histories.get(note.noteId).push(revision);
    serial += 1;
    events.push({ serial, noteId: note.noteId, action, version: note.version });
    return revision;
  }

  function event(note, actor, action) {
    serial += 1;
    events.push({ serial, noteId: note.noteId, action, version: note.version });
  }

  function revisions(noteId) {
    return (histories.get(noteId) || []).slice();
  }

  function count(noteId) {
    return (histories.get(noteId) || []).length;
  }

  function selectRevision(note, version) {
    if (version < 1) throw new Fail("RANGE");
    if (version > note.version) throw new Fail("NOT_FOUND");
    if (version === note.version) throw new Fail("STATE");
    const found = (histories.get(note.noteId) || [])
      .find((revision) => revision.version === version);
    if (!found) throw new Fail("NOT_FOUND");
    return found;
  }

  function eventTotal() {
    return events.length;
  }

  return { record, event, revisions, count, selectRevision, eventTotal };
}

module.exports = { createJournal, MAX_REVISIONS };
