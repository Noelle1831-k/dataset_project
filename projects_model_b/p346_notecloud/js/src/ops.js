"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

const REG_KEYS = ["name", "visibility"];
const ADD_KEYS = ["nb", "title", "tags", "words", "pinned"];
const UPD_KEYS = ["note", "title", "tags", "words", "pinned"];
const RM_KEYS = ["note"];
const RB_KEYS = ["steps"];

function need(params, keys) {
  for (const key of keys) {
    if (params[key] === undefined) {
      throw new lexer.ProtocolError("ARGS");
    }
  }
}

function createEngine(reg, journal) {
  return {
    registry: reg,
    register(params) {
      lexer.rejectUnknown(params, REG_KEYS);
      need(params, REG_KEYS);
      const name = domain.checkName(params.name);
      const visibility = domain.checkVisibility(params.visibility);
      if (reg.nameTaken(name)) {
        throw new lexer.ProtocolError("DUP_NAME");
      }
      const nb = reg.addNotebook(name, visibility);
      reg.touch();
      journal.record({ kind: "add_nb", nb: nb.id, seq: reg.revisionValue() });
      return [`OK NB ${nb.id} ${nb.name} ${nb.visibility}`];
    },
    add(params) {
      lexer.rejectUnknown(params, ADD_KEYS);
      need(params, ["nb", "title", "words"]);
      const nbId = lexer.decodeInt(params.nb);
      const words = lexer.decodeInt(params.words);
      const pinned = lexer.intParam(params, "pinned", ADD_KEYS, 0);
      if (reg.notebook(nbId) === undefined) {
        throw new lexer.ProtocolError("NO_NB");
      }
      const title = domain.checkTitle(params.title);
      const tags = domain.parseTags(params.tags === undefined ? "-" : params.tags);
      domain.checkWords(words);
      domain.checkPinned(pinned);
      const note = reg.addNote(nbId, title, tags, words, pinned);
      reg.touch();
      journal.record({ kind: "add_note", note: note.id, seq: reg.revisionValue() });
      const row = `OK NOTE ${note.id} nb=${note.nb} title=${note.title} ` +
        `tags=${domain.canonicalTags(note.tags)} words=${note.words} ` +
        `pinned=${note.pinned} rev=${note.rev}`;
      return [row];
    },
    update(params) {
      lexer.rejectUnknown(params, UPD_KEYS);
      need(params, ["note"]);
      const fields = ["title", "tags", "words", "pinned"]
        .filter((key) => params[key] !== undefined);
      if (!fields.length) {
        throw new lexer.ProtocolError("ARGS");
      }
      const noteId = lexer.decodeInt(params.note);
      const words = params.words === undefined ? null : lexer.decodeInt(params.words);
      const pinned = params.pinned === undefined ? null : lexer.intParam(params, "pinned", UPD_KEYS, 0);
      const note = reg.note(noteId);
      if (note === undefined) {
        throw new lexer.ProtocolError("NO_NOTE");
      }
      const title = params.title === undefined ? null : domain.checkTitle(params.title);
      const tags = params.tags === undefined ? null : domain.parseTags(params.tags);
      if (words !== null) {
        domain.checkWords(words);
      }
      if (pinned !== null) {
        domain.checkPinned(pinned);
      }
      const before = domain.copyNote(note);
      if (title !== null) {
        note.title = title;
      }
      if (tags !== null) {
        note.tags = tags;
      }
      if (words !== null) {
        note.words = words;
      }
      if (pinned !== null) {
        note.pinned = pinned;
      }
      note.rev += 1;
      reg.touch();
      journal.record({ kind: "upd_note", before, seq: reg.revisionValue() });
      return [`OK UPD ${note.id} rev=${note.rev} ${domain.noteDetail(note)}`];
    },
    remove(params) {
      lexer.rejectUnknown(params, RM_KEYS);
      need(params, RM_KEYS);
      const noteId = lexer.decodeInt(params.note);
      const note = reg.note(noteId);
      if (note === undefined) {
        throw new lexer.ProtocolError("NO_NOTE");
      }
      const snapshot = domain.copyNote(note);
      reg.deleteNote(noteId);
      reg.touch();
      journal.record({ kind: "rm_note", note: snapshot, seq: reg.revisionValue() });
      return [`OK RM ${snapshot.id} nb=${snapshot.nb}`];
    },
    rollback(params) {
      lexer.rejectUnknown(params, RB_KEYS);
      need(params, RB_KEYS);
      const steps = lexer.decodeInt(params.steps);
      const done = journal.undo(reg, steps);
      reg.touch();
      return [`OK RB ${done} rev=${reg.revisionValue()}`];
    },
  };
}

module.exports = { createEngine, need, REG_KEYS };
