/* Stateful mutations, collaboration limits and rollback execution. */
const { Fail, MAX_WORDS } = require("./lexer");
const { ACTIVE, createNote, isActive, sizePolicy } = require("./domain");

function createOperationEngine(registry, journal) {
  function create(noteId, owner, words, tag) {
    if (registry.contains(noteId)) throw new Fail("EXISTS");
    const note = createNote(noteId, owner, tag, words);
    registry.add(note);
    journal.record(note, owner, "create");
    return `OK CREATE id=${noteId} version=1 size=${sizePolicy(words)}`;
  }

  function edit(noteId, delta, actor) {
    const note = registry.lookup(noteId);
    if (delta === 0) throw new Fail("STATE");
    const target = note.words + delta;
    if (target < 0 || target > MAX_WORDS) throw new Fail("RANGE");
    registry.setContent(note, target, note.tag, note.owner);
    note.version += 1;
    journal.record(note, actor, "edit");
    return `OK EDIT id=${noteId} version=${note.version} words=${target} ` +
      `delta=${delta} size=${sizePolicy(target)}`;
  }

  function share(noteId, actor) {
    const note = registry.lookup(noteId);
    const { addCollaborator } = require("./domain");
    addCollaborator(note, actor);
    journal.event(note, actor, "share");
    return `OK SHARE id=${noteId} collaborators=${note.collaborators.length}`;
  }

  function remove(noteId) {
    const note = registry.lookup(noteId);
    registry.tombstone(note);
    journal.event(note, note.owner, "remove");
    return `OK REMOVE id=${noteId} revisions=${journal.count(noteId)}`;
  }

  function restore(noteId, version) {
    const note = registry.lookup(noteId, true);
    const old = journal.selectRevision(note, version);
    const wasDeleted = !isActive(note);
    if (wasDeleted) {
      note.words = old.words;
      note.tag = old.tag;
      note.owner = old.owner;
      note.collaborators = old.collaborators.slice();
      note.status = ACTIVE;
      registry.revive(note);
    } else {
      registry.setContent(note, old.words, old.tag, old.owner);
      note.collaborators = old.collaborators.slice();
    }
    note.version += 1;
    journal.record(note, old.actor, "restore");
    return `OK RESTORE id=${noteId} version=${note.version} ` +
      `from=${version} words=${note.words}`;
  }

  return { create, edit, share, remove, restore };
}

module.exports = { createOperationEngine };
