"use strict";

const domain = require("./domain");
const lex = require("./lexer");
const journalModule = require("./journal");

function createEngine(registry, journal) {
  function register(fields) {
    const player = domain.parseRegister(fields);
    if (registry.has(player.playerId)) {
      throw new lex.ProtocolError("DUPLICATE", "id=" + player.playerId);
    }
    journal.capture(registry);
    registry.add(player);
    return "OK REGISTER id=" + player.playerId + " players=" + registry.count();
  }

  function record(fields) {
    const values = domain.parseRecord(fields);
    const player = registry.get(values.id);
    if (player === undefined) {
      throw new lex.ProtocolError("NOT_FOUND", "id=" + values.id);
    }
    journal.capture(registry);
    player.games += 1;
    player.points += values.points;
    player.assists += values.assists;
    player.minutes += values.minutes;
    if (values.result === "win") {
      player.wins += 1;
    } else if (values.result === "draw") {
      player.draws += 1;
    }
    return "OK RECORD id=" + player.playerId + " games=" + player.games +
      " wins=" + player.wins + " points=" + player.points +
      " assists=" + player.assists + " minutes=" + player.minutes;
  }

  function update(fields) {
    const parsed = domain.parseUpdate(fields);
    const player = registry.get(parsed.id);
    if (player === undefined) {
      throw new lex.ProtocolError("NOT_FOUND", "id=" + parsed.id);
    }
    journal.capture(registry);
    for (const key of ["name", "team", "rating"]) {
      if (Object.prototype.hasOwnProperty.call(parsed.changes, key)) {
        player[key] = parsed.changes[key];
      }
    }
    return "OK UPDATE id=" + player.playerId + " name=" + player.name +
      " team=" + player.team + " rating=" + player.rating;
  }

  function remove(fields) {
    lex.requireFields(fields, ["id"]);
    lex.rejectUnknown(fields, ["id"]);
    const playerId = lex.ident(fields.id, "id", 16);
    const player = registry.get(playerId);
    if (player === undefined) {
      throw new lex.ProtocolError("NOT_FOUND", "id=" + playerId);
    }
    journal.capture(registry);
    registry.remove(playerId);
    return "OK REMOVE id=" + playerId + " players=" + registry.count();
  }

  function rollback(fields) {
    const steps = journalModule.parseRollback(fields);
    const remaining = journal.rewind(registry, steps);
    return "OK ROLLBACK steps=" + steps + " history=" + remaining;
  }

  return { register, record, update, remove, rollback };
}

module.exports = { createEngine };
