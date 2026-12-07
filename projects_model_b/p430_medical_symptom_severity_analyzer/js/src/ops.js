"use strict";
const { asciiId, asciiWord, parseInteger } = require("./lexer");
const { createRecord, cloneRecord, adjustSeverity } = require("./domain");
function createOperations(registry, journal) {
  function log(args) {
    if (args.length !== 4) return ["ERR SYNTAX"];
    const rid = asciiId(args[0]);
    const symptom = asciiWord(args[1]);
    const severity = parseInteger(args[2], 0, 100);
    const day = parseInteger(args[3], 1, 366);
    if (rid === null || symptom === null || severity === null || day === null) return ["ERR ARG"];
    if (registry.has(rid)) return ["ERR DUP"];
    registry.add(createRecord(rid, symptom, severity, day));
    journal.record("LOG", rid, null);
    return [`OK LOG id=${rid} count=${registry.count()}`];
  }
  function update(args) {
    if (args.length !== 2) return ["ERR SYNTAX"];
    const rid = asciiId(args[0]);
    const severity = parseInteger(args[1], 0, 100);
    if (rid === null || severity === null) return ["ERR ARG"];
    const old = registry.get(rid);
    if (old === undefined) return ["ERR NOT_FOUND"];
    journal.record("UPDATE", rid, cloneRecord(old));
    adjustSeverity(old, severity);
    return [`OK UPDATE id=${rid} severity=${severity} revisions=${old.revisions}`];
  }
  function remove(args) {
    if (args.length !== 1) return ["ERR SYNTAX"];
    const rid = asciiId(args[0]);
    if (rid === null) return ["ERR ARG"];
    const old = registry.get(rid);
    if (old === undefined) return ["ERR NOT_FOUND"];
    journal.record("REMOVE", rid, cloneRecord(old));
    registry.remove(rid);
    return [`OK REMOVE id=${rid} count=${registry.count()}`];
  }
  function inspect(args) {
    if (args.length !== 1) return ["ERR SYNTAX"];
    const rid = asciiId(args[0]);
    if (rid === null) return ["ERR ARG"];
    const record = registry.get(rid);
    if (record === undefined) return ["ERR NOT_FOUND"];
    return [`OK INSPECT id=${record.rid} symptom=${record.symptom} severity=${record.severity} day=${record.day} revisions=${record.revisions}`];
  }
  function rollback(args) {
    if (args.length !== 1) return ["ERR SYNTAX"];
    const steps = parseInteger(args[0], 1, 100);
    if (steps === null) return ["ERR ARG"];
    const undone = journal.undo(registry, steps);
    return [`OK ROLLBACK undone=${undone} count=${registry.count()}`];
  }
  return { log, update, remove, inspect, rollback };
}
module.exports = { createOperations };
