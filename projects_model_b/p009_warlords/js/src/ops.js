"use strict";
// Stateful economy, upgrade and battle operations.
const {
  MAX_LEVEL, attackModifier, capacityFor, createWarlord,
  defenseModifier, powerOf,
} = require("./domain");
const { JOURNAL_LIMIT } = require("./journal");
const {
  MAX_GOLD, MAX_ID, MAX_TROOPS, inRange, parseInteger, parseTerrain,
  validName,
} = require("./lexer");

function integerArg(token, low, high) {
  const value = parseInteger(token);
  if (value === null) {
    return { value: null, code: "ARGS" };
  }
  if (!inRange(value, low, high)) {
    return { value: null, code: "RANGE" };
  }
  return { value, code: null };
}

function failure(code) {
  return { ok: false, code };
}

function success(line) {
  return { ok: true, lines: [line] };
}

function createOperations(registry, journal) {
  function register(args) {
    if (args.length !== 5) {
      return failure("ARGS");
    }
    const identArg = integerArg(args[0], 1, MAX_ID);
    if (identArg.code) return failure(identArg.code);
    if (!validName(args[1])) return failure("NAME");
    const terrain = parseTerrain(args[2]);
    if (terrain === null) return failure("TERRAIN");
    const goldArg = integerArg(args[3], 0, MAX_GOLD);
    if (goldArg.code) return failure(goldArg.code);
    const troopArg = integerArg(args[4], 0, MAX_TROOPS);
    if (troopArg.code) return failure(troopArg.code);
    if (registry.get(identArg.value) !== undefined) return failure("EXISTS");
    if (!registry.hasCapacity()) return failure("CAPACITY");
    journal.recordRegister(identArg.value);
    const entity = createWarlord(
      identArg.value, args[1], terrain, goldArg.value, troopArg.value);
    registry.add(entity);
    return success(`OK REGISTERED id=${entity.ident} name=${entity.name} `
      + `terrain=${terrain} power=${powerOf(entity)}`);
  }

  function recruit(args) {
    if (args.length !== 2) return failure("ARGS");
    const identArg = integerArg(args[0], 1, MAX_ID);
    if (identArg.code) return failure(identArg.code);
    const unitArg = integerArg(args[1], 1, MAX_TROOPS);
    if (unitArg.code) return failure(unitArg.code);
    const entity = registry.get(identArg.value);
    if (entity === undefined) return failure("NOT_FOUND");
    if (!entity.active) return failure("STATE");
    const cost = unitArg.value * 5;
    if (entity.gold < cost) return failure("FUNDS");
    if (entity.troops + unitArg.value > capacityFor(entity.level)) {
      return failure("LIMIT");
    }
    journal.recordSingle(entity);
    entity.gold -= cost;
    entity.troops += unitArg.value;
    return success(`OK RECRUITED id=${entity.ident} units=${unitArg.value} `
      + `gold=${entity.gold} troops=${entity.troops} power=${powerOf(entity)}`);
  }

  function upgrade(args) {
    if (args.length !== 1) return failure("ARGS");
    const identArg = integerArg(args[0], 1, MAX_ID);
    if (identArg.code) return failure(identArg.code);
    const entity = registry.get(identArg.value);
    if (entity === undefined) return failure("NOT_FOUND");
    if (!entity.active) return failure("STATE");
    if (entity.level >= MAX_LEVEL) return failure("LIMIT");
    const cost = entity.level * 200;
    if (entity.gold < cost) return failure("FUNDS");
    journal.recordSingle(entity);
    entity.gold -= cost;
    entity.level += 1;
    return success(`OK UPGRADED id=${entity.ident} level=${entity.level} `
      + `gold=${entity.gold} power=${powerOf(entity)}`);
  }

  function march(args) {
    if (args.length !== 3) return failure("ARGS");
    const attackerArg = integerArg(args[0], 1, MAX_ID);
    if (attackerArg.code) return failure(attackerArg.code);
    const targetArg = integerArg(args[1], 1, MAX_ID);
    if (targetArg.code) return failure(targetArg.code);
    const sentArg = integerArg(args[2], 1, 9999);
    if (sentArg.code) return failure(sentArg.code);
    if (attackerArg.value === targetArg.value) return failure("ARGS");
    const attacker = registry.get(attackerArg.value);
    const target = registry.get(targetArg.value);
    if (attacker === undefined || target === undefined) {
      return failure("NOT_FOUND");
    }
    if (!attacker.active || !target.active) return failure("STATE");
    if (sentArg.value > attacker.troops) return failure("TROOPS");
    const attack = sentArg.value * attacker.level * attackModifier(attacker.terrain);
    const defense = target.troops * target.level * defenseModifier(target.terrain);
    journal.recordPair(attacker, target);
    if (attack > defense) {
      const spoil = Math.floor(target.gold / 2);
      attacker.gold += spoil;
      attacker.troops -= sentArg.value;
      attacker.territory += target.territory;
      attacker.wins += 1;
      target.gold -= spoil;
      target.troops = 0;
      target.territory = 0;
      target.losses += 1;
      target.active = false;
      return success(`OK MARCH winner=${attacker.ident} loser=${target.ident} `
        + `spoil=${spoil} attack=${attack} defense=${defense} `
        + `winner_power=${powerOf(attacker)}`);
    }
    const casualties = Math.min(
      target.troops, Math.floor((sentArg.value * attacker.level) / 4));
    attacker.troops -= sentArg.value;
    attacker.losses += 1;
    target.troops -= casualties;
    target.wins += 1;
    return success(`OK MARCH winner=${target.ident} loser=${attacker.ident} `
      + `casualties=${casualties} attack=${attack} defense=${defense} `
      + `winner_power=${powerOf(target)}`);
  }

  function rollback(args) {
    if (args.length !== 1) return failure("ARGS");
    const stepsArg = integerArg(args[0], 1, JOURNAL_LIMIT);
    if (stepsArg.code) return failure(stepsArg.code);
    if (stepsArg.value > journal.size()) return failure("EMPTY");
    journal.replay(registry, stepsArg.value);
    return success(`OK ROLLBACK steps=${stepsArg.value} `
      + `remaining=${journal.size()} total=${registry.count()}`);
  }

  return { register, recruit, upgrade, march, rollback };
}

module.exports = { integerArg, failure, success, createOperations };
