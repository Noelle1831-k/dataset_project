"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const journalKinds = require("./journal");

const BAD_ERR = "ERR BAD_ARG";
const RANGE_ERR = "ERR RANGE";

function createEngine(registry, journal) {
  function integer(token) {
    try {
      return { value: lexer.decodeInt(token), error: false };
    } catch (error) {
      return { value: null, error: true };
    }
  }

  function add(args) {
    const noteId = integer(args[0]);
    const priority = integer(args[4]);
    if (noteId.error || priority.error) {
      return { ok: false, lines: [BAD_ERR] };
    }
    if (!domain.noteFieldsOk(args[1], args[2], args[3], priority.value)) {
      return { ok: false, lines: [BAD_ERR] };
    }
    const note = domain.makeNote(noteId.value, args[1], args[2], args[3],
      priority.value);
    if (note === null) {
      return { ok: false, lines: [RANGE_ERR] };
    }
    if (registry.wasUsed(note.id)) {
      return { ok: false, lines: ["ERR EXISTS"] };
    }
    registry.add(note);
    journal.record(journalKinds.ADD, note);
    return { ok: true, lines: [
      `OK id=${note.id} notebook=${note.notebook} title=${note.title} priority=${note.priority} rev=1`,
    ] };
  }

  function edit(args) {
    const noteId = integer(args[0]);
    const priority = integer(args[3]);
    if (noteId.error || priority.error) {
      return { ok: false, lines: [BAD_ERR] };
    }
    if (!domain.noteFieldsOk("placeholder", args[1], args[2], priority.value)) {
      return { ok: false, lines: [BAD_ERR] };
    }
    const old = registry.get(noteId.value);
    if (old === undefined) {
      return { ok: false, lines: ["ERR NOT_FOUND"] };
    }
    const updated = domain.editedNote(old, args[1], args[2], priority.value);
    if (updated === null) {
      return { ok: false, lines: [RANGE_ERR] };
    }
    journal.record(journalKinds.EDIT, old);
    registry.replace(updated);
    return { ok: true, lines: [
      `OK id=${updated.id} priority=${updated.priority} rev=${updated.rev}`,
    ] };
  }

  function remove(args) {
    const noteId = integer(args[0]);
    if (noteId.error) {
      return { ok: false, lines: [BAD_ERR] };
    }
    const old = registry.get(noteId.value);
    if (old === undefined) {
      return { ok: false, lines: ["ERR NOT_FOUND"] };
    }
    registry.remove(noteId.value);
    journal.record(journalKinds.DELETE, old);
    return { ok: true, lines: [`OK id=${noteId.value} deleted=1`] };
  }

  function undo(args) {
    const steps = integer(args[0]);
    if (steps.error) {
      return { ok: false, lines: [BAD_ERR] };
    }
    if (steps.value < domain.MIN_STEPS || steps.value > domain.MAX_STEPS) {
      return { ok: false, lines: [RANGE_ERR] };
    }
    if (!journal.canReplay(steps.value)) {
      return { ok: false, lines: ["ERR EMPTY"] };
    }
    for (let count = 0; count < steps.value; count += 1) {
      const entry = journal.pop();
      if (entry.kind === journalKinds.ADD) {
        registry.remove(entry.note.id);
      } else if (entry.kind === journalKinds.EDIT) {
        registry.replace(entry.note);
      } else if (entry.kind === journalKinds.DELETE) {
        registry.restore(entry.note);
      }
    }
    return { ok: true, lines: [
      `OK undone=${steps.value} size=${registry.size()}`,
    ] };
  }

  return { add, edit, delete: remove, undo };
}

module.exports = { BAD_ERR, RANGE_ERR, createEngine };
