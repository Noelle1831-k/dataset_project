"use strict";

const lex = require("./lexer");
const dom = require("./domain");

function createOperationEngine(registry, journal) {
  function init(fields) {
    if (!lex.requireFields(fields, dom.INIT_KEYS)) return { code: "BAD_ARG" };
    const cid = lex.decodeId(fields.id);
    const difficulty = lex.decodeChoice(fields.difficulty, dom.DIFFICULTIES);
    const size = lex.decodeInt(fields.size, 4, 12);
    const energy = lex.decodeInt(fields.energy, 0, 100);
    const limit = lex.decodeInt(fields.limit, 1, 200);
    const target = lex.decodeInt(fields.target, 1, 10000);
    if ([cid, difficulty, size, energy, limit, target].some((v) => v === undefined)) {
      return { code: "BAD_ARG" };
    }
    const challenge = dom.buildChallenge([cid, difficulty, size, energy, limit, target]);
    if (challenge === null || !registry.add(challenge)) return { code: "BAD_ARG" };
    return { code: "OK", challenge };
  }

  function move(fields) {
    if (!lex.requireFields(fields, ["id", "points", "cost"])) return { code: "BAD_ARG" };
    const cid = lex.decodeId(fields.id);
    const points = lex.decodeInt(fields.points, 0, 1000);
    const cost = lex.decodeInt(fields.cost, 0, 100);
    if (cid === undefined || points === undefined || cost === undefined) {
      return { code: "BAD_ARG" };
    }
    const challenge = registry.get(cid);
    if (challenge === undefined) return { code: "NOT_FOUND" };
    if (dom.isFinished(challenge)) return { code: "STATE" };
    if (cost > challenge.energy) return { code: "ENERGY" };
    if (challenge.moves + 1 > challenge.limit) return { code: "LIMIT" };
    journal.record(cid, dom.snapshotOf(challenge));
    challenge.moves += 1;
    challenge.energy -= cost;
    challenge.score += points;
    if (challenge.score >= challenge.target) challenge.status = "completed";
    else if (challenge.energy === 0 || challenge.moves === challenge.limit) challenge.status = "failed";
    return { code: "OK", challenge };
  }

  function undo(fields) {
    if (!lex.requireFields(fields, ["id"])) return { code: "BAD_ARG" };
    const cid = lex.decodeId(fields.id);
    if (cid === undefined) return { code: "BAD_ARG" };
    const challenge = registry.get(cid);
    if (challenge === undefined) return { code: "NOT_FOUND" };
    const snapshot = journal.rollback(cid);
    if (snapshot === undefined) return { code: "EMPTY" };
    dom.restoreChallenge(challenge, snapshot);
    return { code: "OK", challenge };
  }

  return { registry, journal, init, move, undo };
}

module.exports = { createOperationEngine };
