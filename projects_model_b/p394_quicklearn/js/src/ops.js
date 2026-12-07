"use strict";

const { ProtocolError, parseInteger, parseName } = require("./lexer");
const { createEntry, mergeEntry, quickScore } = require("./domain");

function createOperations(repository, journal) {
  function register(fields) {
    const entry = createEntry(fields);
    if (!repository.add(entry)) throw new ProtocolError("CONFLICT");
    journal.record("REGISTER", null, entry);
    return {
      lines: [`OK REGISTER id=${entry.id} score=${quickScore(entry)} total=${repository.size()}`],
      stop: false,
    };
  }

  function update(fields) {
    const entryId = parseName(fields, "id", 24, true);
    const before = repository.get(entryId);
    if (before === undefined) throw new ProtocolError("NOT_FOUND");
    const after = mergeEntry(before, fields);
    repository.replace(after);
    journal.record("UPDATE", before, after);
    return {
      lines: [`OK UPDATE id=${after.id} score=${quickScore(after)} total=${repository.size()}`],
      stop: false,
    };
  }

  function remove(fields) {
    const entryId = parseName(fields, "id", 24, true);
    const removed = repository.remove(entryId);
    if (removed === undefined) throw new ProtocolError("NOT_FOUND");
    journal.record("REMOVE", removed, null);
    return {
      lines: [`OK REMOVE id=${entryId} total=${repository.size()}`],
      stop: false,
    };
  }

  function rollback(fields) {
    const steps = parseInteger(fields, "steps", 1, 100, 1, false);
    if (journal.empty()) throw new ProtocolError("EMPTY");
    const reverted = journal.undo(repository, steps);
    return {
      lines: [`OK ROLLBACK steps=${reverted.length} total=${repository.size()} ids=${reverted.join(",")}`],
      stop: false,
    };
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
