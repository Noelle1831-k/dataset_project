"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const { ProtocolError } = lexer;

function hasOwn(object, key) {
  return Object.prototype.hasOwnProperty.call(object, key);
}

function createOperationEngine(repository, journal) {
  function register(pairs) {
    lexer.rejectExtra(pairs, ["id", "from", "to", "length", "speed",
      "capacity", "volume", "incidents", "status"]);
    const sid = lexer.parseIdArg(pairs, "id");
    const origin = lexer.parseIdArg(pairs, "from");
    const dest = lexer.parseIdArg(pairs, "to");
    const lengthM = lexer.parseIntArg(pairs, "length", 1, 200000, true);
    const speedKph = lexer.parseIntArg(pairs, "speed", 1, 200, true);
    const capacityVph = lexer.parseIntArg(pairs, "capacity", 1, 100000, true);
    const volumeVph = lexer.parseIntArg(pairs, "volume", 0, 100000, false, 0);
    const incidents = lexer.parseIntArg(pairs, "incidents", 0, 10, false, 0);
    const status = lexer.parseStatus(pairs, domain.STATUS_OPEN);
    const segment = domain.createSegment(sid, origin, dest, lengthM, speedKph,
      capacityVph, volumeVph, incidents, status, repository.allocateSeq());
    if (!domain.invariant(segment)) {
      throw new ProtocolError("STATE");
    }
    repository.add(segment);
    journal.record("REGISTER", sid, null, segment);
    return mutationLines("REGISTER", segment);
  }

  function update(pairs) {
    lexer.rejectExtra(pairs, ["id", "from", "to", "length", "speed",
      "capacity", "volume", "incidents", "status"]);
    const sid = lexer.parseIdArg(pairs, "id");
    const editable = ["from", "to", "length", "speed", "capacity",
      "volume", "incidents", "status"];
    if (!editable.some((key) => hasOwn(pairs, key))) {
      throw new ProtocolError("SYNTAX");
    }
    const before = repository.get(sid);
    const after = { ...before };
    after.origin = lexer.parseIdArg(pairs, "from", false, before.origin);
    after.dest = lexer.parseIdArg(pairs, "to", false, before.dest);
    after.lengthM = lexer.parseIntArg(pairs, "length", 1, 200000, false, before.lengthM);
    after.speedKph = lexer.parseIntArg(pairs, "speed", 1, 200, false, before.speedKph);
    after.capacityVph = lexer.parseIntArg(pairs, "capacity", 1, 100000, false, before.capacityVph);
    after.volumeVph = lexer.parseIntArg(pairs, "volume", 0, 100000, false, before.volumeVph);
    after.incidents = lexer.parseIntArg(pairs, "incidents", 0, 10, false, before.incidents);
    after.status = lexer.parseStatus(pairs, before.status);
    if (!domain.invariant(after)) {
      throw new ProtocolError("STATE");
    }
    repository.restore(after);
    journal.record("UPDATE", sid, before, after);
    return mutationLines("UPDATE", after);
  }

  function remove(pairs) {
    lexer.rejectExtra(pairs, ["id"]);
    const sid = lexer.parseIdArg(pairs, "id");
    const before = repository.get(sid);
    repository.drop(sid);
    journal.record("REMOVE", sid, before, null);
    return ["OK REMOVE id=" + sid];
  }

  function rollback(pairs) {
    lexer.rejectExtra(pairs, ["n"]);
    const count = lexer.parseIntArg(pairs, "n", 1, 100, false, 1);
    if (journal.empty()) {
      throw new ProtocolError("EMPTY");
    }
    const reverted = journal.rewind(repository, count);
    return ["OK ROLLBACK reverted=" + reverted + " remaining=" + journal.size()];
  }

  function requiresAlert(segment) {
    return segment.status === domain.STATUS_CLOSED ||
      domain.congestionBps(segment, 1) >= 8500;
  }

  function mutationLines(verb, segment) {
    const lines = ["OK " + verb + " id=" + segment.sid];
    if (requiresAlert(segment)) {
      const score = domain.congestionBps(segment, 1);
      lines.push("ALERT id=" + segment.sid + " congestion_bps=" + score);
    }
    return lines;
  }

  return { repository, register, update, remove, rollback, requiresAlert };
}

module.exports = { createOperationEngine };
