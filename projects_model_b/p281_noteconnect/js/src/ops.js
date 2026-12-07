"use strict";

const { DomainError, createNote, linkNotes, shouldAlert, unlinkAll } = require("./domain");
const { JournalError } = require("./journal");

function success(...lines) {
  return { ok: true, code: "", lines };
}

function failure(code) {
  return { ok: false, code, lines: [] };
}

function createOps(registry, journal) {
  function add(noteId, title, tag, score) {
    if (registry.has(noteId)) {
      return failure("EXISTS");
    }
    const note = createNote(noteId, title, tag, score);
    journal.record(registry.snapshotSource());
    registry.add(note);
    const lines = [`OK ADD ${noteId}`];
    if (shouldAlert(score)) {
      lines.push(`ALERT ${noteId} HIGH`);
    }
    return success(...lines);
  }

  function link(source, target) {
    if (source === target) {
      return failure("BAD_ARG");
    }
    if (!registry.has(source) || !registry.has(target)) {
      return failure("NOT_FOUND");
    }
    if (registry.get(source).links.has(target)) {
      return failure("EXISTS");
    }
    journal.record(registry.snapshotSource());
    try {
      linkNotes(registry.snapshotSource(), source, target);
    } catch (error) {
      if (error instanceof DomainError) {
        return failure(error.code);
      }
      throw error;
    }
    return success(`OK LINK ${source} ${target}`);
  }

  function update(noteId, tag, score) {
    const note = registry.get(noteId);
    if (!note) {
      return failure("NOT_FOUND");
    }
    journal.record(registry.snapshotSource());
    note.tag = tag;
    note.score = score;
    const lines = [`OK UPDATE ${noteId}`];
    if (shouldAlert(score)) {
      lines.push(`ALERT ${noteId} HIGH`);
    }
    return success(...lines);
  }

  function remove(noteId) {
    if (!registry.has(noteId)) {
      return failure("NOT_FOUND");
    }
    journal.record(registry.snapshotSource());
    unlinkAll(registry.snapshotSource(), noteId);
    registry.remove(noteId);
    return success(`OK REMOVE ${noteId} notes=${registry.count()}`);
  }

  function rollback(steps) {
    try {
      journal.rollback(steps, registry);
    } catch (error) {
      if (error instanceof JournalError) {
        return failure(error.code);
      }
      throw error;
    }
    return success(`OK ROLLBACK ${steps} notes=${registry.count()}`);
  }

  return { registry, journal, add, link, update, remove, rollback };
}

module.exports = { success, failure, createOps };
