"use strict";

const { LexError, requireKeys, optionalInt } = require("./lexer");
const {
  KINDS, VERDICTS, buildRecord, cloneRecord, normalizeEnum,
  validId, riskBand, actionFor,
} = require("./domain");
const { createRegistry, MAX_RECORDS } = require("./registry");
const { createJournal } = require("./journal");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function snapshot() {
    journal.capture(registry.snapshot());
  }

  function register(args) {
    requireKeys(args, ["id", "name", "kind", "score", "verdict"],
      ["id", "name", "kind", "score"]);
    if (!validId(args.id)) throw new LexError("ID");
    const kind = normalizeEnum(args.kind, KINDS, "KIND");
    const score = optionalInt(args, "score", 0);
    if (score < 0 || score > 10000) throw new LexError("SCORE");
    const verdict = Object.hasOwn(args, "verdict")
      ? normalizeEnum(args.verdict, VERDICTS, "VERDICT") : "CLEAN";
    const record = buildRecord(args.id, args.name, kind, score, verdict);
    if (registry.contains(record.id)) throw new LexError("DUPLICATE");
    if (registry.size() >= MAX_RECORDS) throw new LexError("CAPACITY");
    snapshot();
    registry.insert(record);
    return [`OK REGISTERED id=${record.id} kind=${record.kind} score=${record.score} `
      + `verdict=${record.verdict} band=${riskBand(record.score)} `
      + `action=${actionFor(record.verdict)}`];
  }

  function update(args) {
    requireKeys(args, ["id", "score", "verdict"], ["id"]);
    if (!Object.hasOwn(args, "score") && !Object.hasOwn(args, "verdict")) {
      throw new LexError("ARGS");
    }
    if (!validId(args.id)) throw new LexError("ID");
    const current = registry.get(args.id);
    if (current === undefined) throw new LexError("NOT_FOUND");
    const score = optionalInt(args, "score", current.score);
    if (score < 0 || score > 10000) throw new LexError("SCORE");
    const verdict = Object.hasOwn(args, "verdict")
      ? normalizeEnum(args.verdict, VERDICTS, "VERDICT") : current.verdict;
    const record = cloneRecord(current);
    record.score = score;
    record.verdict = verdict;
    snapshot();
    registry.replace(record);
    return [`OK UPDATED id=${record.id} score=${record.score} verdict=${record.verdict} `
      + `band=${riskBand(record.score)} action=${actionFor(record.verdict)}`];
  }

  function remove(args) {
    requireKeys(args, ["id"], ["id"]);
    if (!validId(args.id)) throw new LexError("ID");
    const current = registry.get(args.id);
    if (current === undefined) throw new LexError("NOT_FOUND");
    snapshot();
    registry.remove(current.id);
    return [`OK REMOVED id=${current.id}`];
  }

  function rollback(args) {
    requireKeys(args, ["n"], []);
    const steps = optionalInt(args, "n", 1);
    if (steps < 1 || steps > 100) throw new LexError("RANGE");
    const actual = journal.rollback(registry, steps);
    return [`OK ROLLBACK steps=${steps} restored=${actual}`];
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperationEngine };
