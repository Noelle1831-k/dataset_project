"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

function createOperations(repository, journal) {
  function successLines(command, record) {
    const lines = [
      "OK " + command + " " + record.fileId + " " + record.bps + " " + record.heat
    ];
    if (record.bps < domain.CRITICAL_BELOW) lines.push("ALERT " + record.fileId);
    return lines;
  }

  function register(args) {
    if (args.length !== 4) return ["ERR SYNTAX"];
    const [fileId, path, totalText, coveredText] = args;
    if (!lexer.validIdentifier(fileId) || !lexer.validPath(path)) return ["ERR ARG"];
    const total = lexer.parseUint(totalText, 1, domain.MAX_TOTAL);
    const covered = lexer.parseUint(coveredText, 0, domain.MAX_TOTAL);
    if (total === null || covered === null || covered > total) return ["ERR RANGE"];
    if (repository.get(fileId) !== null) return ["ERR EXISTS"];
    const record = domain.createRecord(fileId, path, total, covered);
    if (record === null) return ["ERR RANGE"];
    repository.add(record);
    journal.record("REGISTER", fileId, null);
    return successLines("REGISTER", record);
  }

  function update(args) {
    if (args.length !== 3) return ["ERR SYNTAX"];
    const [fileId, totalText, coveredText] = args;
    if (!lexer.validIdentifier(fileId)) return ["ERR ARG"];
    const before = repository.get(fileId);
    if (before === null) return ["ERR NOTFOUND"];
    const total = lexer.parseUint(totalText, 1, domain.MAX_TOTAL);
    const covered = lexer.parseUint(coveredText, 0, domain.MAX_TOTAL);
    if (total === null || covered === null || covered > total) return ["ERR RANGE"];
    const after = domain.replaceMeasurements(before, total, covered);
    if (after === null) return ["ERR RANGE"];
    repository.update(after);
    journal.record("UPDATE", fileId, before);
    return successLines("UPDATE", after);
  }

  function remove(args) {
    if (args.length !== 1) return ["ERR SYNTAX"];
    const fileId = args[0];
    if (!lexer.validIdentifier(fileId)) return ["ERR ARG"];
    const before = repository.get(fileId);
    if (before === null) return ["ERR NOTFOUND"];
    repository.remove(fileId);
    journal.record("REMOVE", fileId, before);
    return ["OK REMOVE " + fileId];
  }

  function rollback(args) {
    if (args.length > 1) return ["ERR SYNTAX"];
    let count = 1;
    if (args.length === 1) {
      const parsed = lexer.parseUint(args[0], 1, 1000);
      if (parsed === null) return ["ERR RANGE"];
      count = parsed;
    }
    if (journal.depth() < count) return ["ERR EMPTY"];
    const reverted = journal.undo(repository, count);
    return ["OK ROLLBACK " + reverted + " " + repository.count()];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
