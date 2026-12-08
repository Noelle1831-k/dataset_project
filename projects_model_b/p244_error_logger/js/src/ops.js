"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const REGISTER_KEYS = ["id", "project", "module", "severity", "occurrences", "msg"];
const UPDATE_KEYS = ["id", "severity", "occurrences", "msg"];

function createOperations(registry, journal) {
  function severityArg(args) {
    const value = lexer.decodeName(args.severity);
    if (!domain.validSeverity(value)) throw new lexer.ParseError("ARG");
    return value;
  }

  function register(args) {
    lexer.requireKeys(args, REGISTER_KEYS, ["id", "project", "module", "severity"]);
    const errorId = lexer.decodeName(args.id, 16);
    const project = lexer.decodeName(args.project, 20);
    const moduleName = lexer.decodeName(args.module, 20);
    const severity = severityArg(args);
    const occurrences = lexer.decodeInt(args.occurrences ?? "1", 1, 1000);
    const message = lexer.decodeMessage(args.msg ?? "UNSPECIFIED");
    if (registry.has(errorId)) return [false, ["ERR DUPLICATE"]];
    journal.record(registry.snapshot());
    const tick = registry.bumpTick();
    const record = domain.makeRecord(errorId, project, moduleName, severity, occurrences, message, tick);
    registry.add(record);
    return [true, [`OK REGISTERED id=${errorId} tick=${tick} score=${domain.riskScore(record, tick)}`]];
  }

  function update(args) {
    lexer.requireKeys(args, UPDATE_KEYS, ["id"]);
    if (!("severity" in args) && !("occurrences" in args) && !("msg" in args)) {
      throw new lexer.ParseError("ARG");
    }
    const errorId = lexer.decodeName(args.id, 16);
    const record = registry.get(errorId);
    if (record === undefined) return [false, ["ERR NOT_FOUND"]];
    const severity = "severity" in args ? severityArg(args) : record.severity;
    const occurrences = "occurrences" in args
      ? lexer.decodeInt(args.occurrences, 1, 1000) : record.occurrences;
    const message = "msg" in args ? lexer.decodeMessage(args.msg) : record.msg;
    journal.record(registry.snapshot());
    const tick = registry.bumpTick();
    record.severity = severity;
    record.occurrences = occurrences;
    record.msg = message;
    record.updated = tick;
    return [true, [`OK UPDATED id=${errorId} tick=${tick} score=${domain.riskScore(record, tick)}`]];
  }

  function resolve(args) {
    lexer.requireKeys(args, ["id"], ["id"]);
    const errorId = lexer.decodeName(args.id, 16);
    const record = registry.get(errorId);
    if (record === undefined) return [false, ["ERR NOT_FOUND"]];
    if (record.status === "RESOLVED") return [false, ["ERR STATE"]];
    journal.record(registry.snapshot());
    const tick = registry.bumpTick();
    record.status = "RESOLVED";
    record.updated = tick;
    return [true, [`OK RESOLVED id=${errorId} tick=${tick}`]];
  }

  function rollback(args) {
    lexer.requireKeys(args, ["steps"], ["steps"]);
    const steps = lexer.decodeInt(args.steps, 1, 1000);
    if (journal.isEmpty()) return [false, ["ERR EMPTY"]];
    const snapshot = journal.rewind(steps);
    if (snapshot === null) return [false, ["ERR RANGE"]];
    registry.restore(snapshot);
    return [true, [`OK ROLLBACK steps=${steps} tick=${registry.getTick()} records=${registry.count()}`]];
  }

  return { register, update, resolve, rollback };
}

module.exports = { createOperations };
