"use strict";

const { ACTIVE, BOARD_MIN, BOARD_MAX, FACTIONS, makeUnit, canAct } =
  require("./domain");
const {
  LexError, parseId, parseInteger, parseToken, requireFields,
} = require("./lexer");

function createOperations(repository, journal) {
  function initialize(fields) {
    requireFields(fields, ["name", "target"]);
    const name = parseToken(fields.name);
    const target = parseInteger(fields.target, 1, 10000);
    repository.reset(name, target);
    journal.clear();
    return [`OK INIT name=${name} target=${target} units=0`];
  }

  function deploy(fields) {
    requireFields(fields, ["id", "faction", "x", "y", "power", "supply"]);
    if (!repository.state.initialized) {
      throw new LexError("NOT_INITIALIZED");
    }
    const uid = parseId(fields.id);
    const faction = fields.faction;
    if (!FACTIONS.includes(faction)) {
      throw new LexError("BAD_ARG");
    }
    const x = parseInteger(fields.x, BOARD_MIN, BOARD_MAX);
    const y = parseInteger(fields.y, BOARD_MIN, BOARD_MAX);
    const power = parseInteger(fields.power, 1, 1000);
    const supply = parseInteger(fields.supply, 0, 1000);
    if (repository.exists(uid)) {
      throw new LexError("DUPLICATE_ID");
    }
    const unit = makeUnit(uid, faction, x, y, power, supply);
    journal.record("DEPLOY", repository.snapshot());
    repository.add(unit);
    return [
      `OK DEPLOY id=${uid} faction=${faction} x=${x} y=${y} ` +
      `power=${power} supply=${supply}`,
    ];
  }

  function move(fields) {
    requireFields(fields, ["id", "dx", "dy", "cost"]);
    const uid = parseId(fields.id);
    const unit = repository.get(uid);
    if (!unit) {
      throw new LexError("NOT_FOUND");
    }
    if (!canAct(unit)) {
      throw new LexError("UNIT_ROUTED");
    }
    const dx = parseInteger(fields.dx, -50, 50);
    const dy = parseInteger(fields.dy, -50, 50);
    const cost = parseInteger(fields.cost, 0, 1000);
    const nx = unit.x + dx;
    const ny = unit.y + dy;
    if (nx < BOARD_MIN || nx > BOARD_MAX || ny < BOARD_MIN || ny > BOARD_MAX) {
      throw new LexError("BOUNDS");
    }
    if (cost > unit.supply) {
      throw new LexError("INSUFFICIENT_SUPPLY");
    }
    journal.record("MOVE", repository.snapshot());
    unit.x = nx;
    unit.y = ny;
    unit.supply -= cost;
    repository.state.mutations += 1;
    const lines = [`OK MOVE id=${uid} x=${nx} y=${ny} supply=${unit.supply}`];
    if (unit.supply <= 10) {
      lines.push(`ALERT type=LOW_SUPPLY id=${uid} supply=${unit.supply}`);
    }
    return lines;
  }

  function engage(fields) {
    requireFields(fields, ["attacker", "defender"]);
    const attackerId = parseId(fields.attacker);
    const defenderId = parseId(fields.defender);
    if (attackerId === defenderId) {
      throw new LexError("BAD_ARG");
    }
    const attacker = repository.get(attackerId);
    const defender = repository.get(defenderId);
    if (!attacker || !defender) {
      throw new LexError("NOT_FOUND");
    }
    if (!canAct(attacker) || !canAct(defender)) {
      throw new LexError("UNIT_ROUTED");
    }
    const distance = Math.abs(attacker.x - defender.x) +
      Math.abs(attacker.y - defender.y);
    const damage = Math.max(
      1,
      Math.floor((attacker.power * 100) / (100 + distance)) +
      Math.floor(attacker.supply / 25),
    );
    const supplyCost = Math.min(
      attacker.supply,
      10 + Math.floor(attacker.power / 20),
    );
    journal.record("ENGAGE", repository.snapshot());
    attacker.supply -= supplyCost;
    defender.power = Math.max(0, defender.power - damage);
    defender.status = defender.power > 0 ? ACTIVE : "ROUTED";
    repository.state.mutations += 1;
    const lines = [
      `OK ENGAGE attacker=${attackerId} defender=${defenderId} ` +
      `damage=${damage} defender_power=${defender.power} ` +
      `defender_status=${defender.status} ` +
      `attacker_supply=${attacker.supply}`,
    ];
    if (defender.status !== ACTIVE) {
      lines.push(`ALERT type=ROUTED id=${defenderId}`);
    }
    return lines;
  }

  function rollback(fields) {
    requireFields(fields, ["steps"]);
    const steps = parseInteger(fields.steps, 1, 100);
    const entry = journal.rewind(steps);
    if (!entry) {
      throw new LexError("NOT_ENOUGH_HISTORY");
    }
    repository.restore(entry.state);
    const units = Object.keys(repository.state.units).length;
    return [`OK ROLLBACK steps=${steps} units=${units}`];
  }

  return { initialize, deploy, move, engage, rollback };
}

module.exports = { createOperations };
