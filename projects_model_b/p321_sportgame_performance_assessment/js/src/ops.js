"use strict";

const { FIELDS, fieldInRange, makeAthlete, makeRecord, validSport, validToken } = require("./domain");
const { exactKeys, intKey, parseArgs, parseInteger } = require("./lexer");

function fail(code) {
  return { ok: false, lines: ["ERR " + code] };
}

function parseRecordId(text) {
  if (typeof text !== "string" || text.length < 2 || text[0] !== "R") return null;
  if (!/^[0-9]+$/.test(text.slice(1))) return null;
  return parseInteger(text.slice(1));
}

function createOperationEngine(registry, journal) {
  const engine = {
    registry,
    journal,
    handle(command, tokens) {
      const args = parseArgs(tokens.slice(1));
      if (command === "REGISTER") return engine.register(args);
      if (command === "LOG") return engine.log(args);
      if (command === "UPDATE") return engine.update(args);
      if (command === "REMOVE") return engine.remove(args);
      if (command === "ROLLBACK") return engine.rollback(args);
      return fail("CMD");
    },
    register(args) {
      if (!exactKeys(args, ["athlete", "sport", "position"])) return fail("SYNTAX");
      const athlete = makeAthlete(args.athlete, args.sport, args.position);
      if (athlete === null) return fail("ARG");
      if (registry.getAthlete(args.athlete) !== undefined) return fail("DUP_ID");
      journal.capture(registry);
      registry.addAthlete(athlete);
      return { ok: true, lines: [`OK REGISTER athlete=${args.athlete} sport=${args.sport} position=${args.position}`] };
    },
    log(args) {
      if (!exactKeys(args, ["athlete", "match", "goals", "assists", "minutes", "rating"])) return fail("SYNTAX");
      const values = [intKey(args, "goals"), intKey(args, "assists"), intKey(args, "minutes"), intKey(args, "rating")];
      if (values.some((value) => value === null)) return fail("ARG");
      if (!validToken(args.athlete) || !validToken(args.match)) return fail("ARG");
      if (registry.getAthlete(args.athlete) === undefined) return fail("NOT_FOUND");
      for (let i = 0; i < FIELDS.length; i += 1) {
        if (!fieldInRange(FIELDS[i], values[i])) return fail("BOUNDS");
      }
      if (registry.matchExists(args.athlete, args.match)) return fail("DUP_MATCH");
      journal.capture(registry);
      const rec = registry.nextRecordId();
      registry.addRecord(makeRecord(rec, args.athlete, args.match, values[0], values[1], values[2], values[3]));
      return { ok: true, lines: [`OK LOG rec=R${rec} athlete=${args.athlete} match=${args.match}`] };
    },
    update(args) {
      if (!exactKeys(args, ["rec", "field", "value"])) return fail("SYNTAX");
      if (!FIELDS.includes(args.field)) return fail("ARG");
      const recId = parseRecordId(args.rec);
      if (recId === null) return fail("ARG");
      const value = intKey(args, "value");
      if (value === null) return fail("ARG");
      const record = registry.getRecord(recId);
      if (record === undefined) return fail("NOT_FOUND");
      if (!fieldInRange(args.field, value)) return fail("BOUNDS");
      journal.capture(registry);
      record[args.field] = value;
      return { ok: true, lines: [`OK UPDATE rec=R${recId} field=${args.field} value=${value}`] };
    },
    remove(args) {
      if (!exactKeys(args, ["rec"])) return fail("SYNTAX");
      const recId = parseRecordId(args.rec);
      if (recId === null) return fail("ARG");
      const record = registry.getRecord(recId);
      if (record === undefined) return fail("NOT_FOUND");
      journal.capture(registry);
      registry.removeRecord(recId);
      return { ok: true, lines: [`OK REMOVE rec=R${recId} athlete=${record.athlete}`] };
    },
    rollback(args) {
      if (!exactKeys(args, ["steps"])) return fail("SYNTAX");
      const steps = intKey(args, "steps");
      if (steps === null) return fail("ARG");
      const code = journal.canUndo(steps);
      if (code !== null) return fail(code);
      journal.undo(registry, steps);
      return { ok: true, lines: [`OK ROLLBACK steps=${steps} history=${journal.depth()}`] };
    }
  };
  return engine;
}

module.exports = { createOperationEngine };
