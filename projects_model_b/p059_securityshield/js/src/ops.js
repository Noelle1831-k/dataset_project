"use strict";

const {
  QUARANTINE_RISK, buildDevice, validateId, validateKind,
  validateScore, validateStatus, snapshotDevice,
} = require("./domain");
const { CommandError, decodeInteger } = require("./lexer");

function createEngine(repository, journal) {
  function register(tokens) {
    if (tokens.length !== 4) throw new CommandError("SYNTAX");
    const id = validateId(tokens[1]);
    const kind = validateKind(tokens[2]);
    const score = validateScore(tokens[3]);
    if (repository.has(id)) throw new CommandError("EXISTS");
    journal.record("register", id, null);
    repository.add(buildDevice(id, kind, score));
    return [`OK REGISTER id=${id} kind=${kind} score=${score} status=active`];
  }

  function update(tokens) {
    if (tokens.length !== 4) throw new CommandError("SYNTAX");
    const id = validateId(tokens[1]);
    const score = validateScore(tokens[2]);
    const status = validateStatus(tokens[3]);
    const device = repository.get(id);
    if (device === undefined) throw new CommandError("NOT_FOUND");
    journal.record("update", id, snapshotDevice(device));
    device.score = score;
    device.status = status;
    repository.replace(device);
    return [`OK UPDATE id=${id} score=${score} status=${status}`];
  }

  function remove(tokens) {
    if (tokens.length !== 2) throw new CommandError("SYNTAX");
    const id = validateId(tokens[1]);
    const device = repository.get(id);
    if (device === undefined) throw new CommandError("NOT_FOUND");
    journal.record("remove", id, snapshotDevice(device));
    repository.remove(id);
    return [`OK REMOVE id=${id} remaining=${repository.size()}`];
  }

  function scan(tokens) {
    if (tokens.length !== 3) throw new CommandError("SYNTAX");
    const id = validateId(tokens[1]);
    const severity = decodeInteger(tokens[2], 1, 5, "BAD_SEVERITY");
    const device = repository.get(id);
    if (device === undefined) throw new CommandError("NOT_FOUND");
    journal.record("scan", id, snapshotDevice(device));
    device.risk += severity * 10;
    device.scans += 1;
    let quarantined = false;
    if (device.status === "active" && device.risk >= QUARANTINE_RISK) {
      device.status = "quarantined";
      quarantined = true;
    }
    repository.replace(device);
    const alert = severity >= 4 || quarantined ? 1 : 0;
    return [`OK SCAN id=${id} severity=${severity} risk=${device.risk} status=${device.status} alert=${alert}`];
  }

  function rollback(tokens) {
    if (tokens.length !== 2) throw new CommandError("SYNTAX");
    const steps = decodeInteger(tokens[1], 1, 1000, "BAD_ARG");
    if (steps > journal.size()) throw new CommandError("EMPTY");
    for (let index = 0; index < steps; index += 1) {
      const entry = journal.pop();
      if (entry === null) throw new CommandError("EMPTY");
      if (entry.op === "register") {
        repository.remove(entry.id);
      } else if (entry.previous !== null) {
        repository.restore(entry.previous);
      }
    }
    return [`OK ROLLBACK steps=${steps} remaining=${journal.size()} devices=${repository.size()}`];
  }

  return { register, update, remove, scan, rollback };
}

module.exports = { createEngine };
