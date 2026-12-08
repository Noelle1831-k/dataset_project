"use strict";
// Stateful operations, policy gates, and deterministic battle resolution.

const { createUnit, typeValid, battleScore, afterBattle, GARRISON,
  MARCHING, FORTIFIED } = require("./domain");
const { parseIntStrict, requireKeys, validId, validSector } = require("./lexer");

const ACTIONS = ["march", "fortify", "rally", "disband", "assault"];

function createOperations(world, registry, journal) {
  function fail(code) {
    return { ok: false, lines: [`ERR ${code}`] };
  }

  function record() {
    journal.record(world, registry);
  }

  function init(parsed) {
    if (requireKeys(parsed, ["supply", "capacity"])) {
      return fail("SYNTAX");
    }
    const supply = parseIntStrict(parsed.args.supply, 0, 1000000);
    if (supply.error) {
      return fail(supply.error);
    }
    const capacity = parseIntStrict(parsed.args.capacity, 1, 1000);
    if (capacity.error) {
      return fail(capacity.error);
    }
    world.initialized = true;
    world.supply = supply.value;
    world.capacity = capacity.value;
    world.tick = 0;
    registry.clear();
    journal.clear();
    return { ok: true, lines: [
      `OK INIT supply=${supply.value} capacity=${capacity.value} units=0 tick=0`,
    ] };
  }

  function deploy(parsed) {
    if (!world.initialized) {
      return fail("NO_INIT");
    }
    if (requireKeys(parsed, ["id", "type", "power", "upkeep", "sector"])) {
      return fail("SYNTAX");
    }
    const uid = parsed.args.id;
    const kind = parsed.args.type.toLowerCase();
    const sector = parsed.args.sector;
    if (!validId(uid) || !validSector(sector)) {
      return fail("BAD_ARG");
    }
    if (!typeValid(kind)) {
      return fail("UNKNOWN_TYPE");
    }
    const power = parseIntStrict(parsed.args.power, 1, 9999);
    if (power.error) {
      return fail(power.error);
    }
    const upkeep = parseIntStrict(parsed.args.upkeep, 0, 9999);
    if (upkeep.error) {
      return fail(upkeep.error);
    }
    if (registry.get(uid) !== undefined) {
      return fail("DUPLICATE");
    }
    if (registry.count() + 1 > world.capacity) {
      return fail("CAPACITY");
    }
    if (registry.totalUpkeep() + upkeep.value > world.supply) {
      return fail("SUPPLY");
    }
    record();
    registry.add(createUnit(uid, kind, power.value, upkeep.value, sector));
    world.tick += 1;
    const left = world.supply - registry.totalUpkeep();
    return { ok: true, lines: [
      `OK DEPLOY id=${uid} type=${kind} power=${power.value} upkeep=${upkeep.value} ` +
      `sector=${sector} supply_left=${left} tick=${world.tick}`,
    ] };
  }

  function order(parsed) {
    if (!world.initialized) {
      return fail("NO_INIT");
    }
    if (requireKeys(parsed, ["id", "action"], ["sector", "target"])) {
      return fail("SYNTAX");
    }
    const uid = parsed.args.id;
    const action = parsed.args.action.toLowerCase();
    if (!validId(uid) || !ACTIONS.includes(action)) {
      return fail("BAD_ARG");
    }
    const unit = registry.get(uid);
    if (unit === undefined) {
      return fail("NOT_FOUND");
    }
    if (action === "march") {
      if (parsed.args.sector === undefined || parsed.args.target !== undefined) {
        return fail("SYNTAX");
      }
      const sector = parsed.args.sector;
      if (!validSector(sector)) {
        return fail("BAD_ARG");
      }
      record();
      unit.sector = sector;
      unit.status = MARCHING;
      world.tick += 1;
      return { ok: true, lines: [
        `OK ORDER id=${uid} action=march sector=${sector} status=${MARCHING} tick=${world.tick}`,
      ] };
    }
    if (action === "fortify") {
      if (parsed.args.sector !== undefined || parsed.args.target !== undefined) {
        return fail("SYNTAX");
      }
      record();
      unit.status = FORTIFIED;
      world.tick += 1;
      return { ok: true, lines: [
        `OK ORDER id=${uid} action=fortify status=${FORTIFIED} tick=${world.tick}`,
      ] };
    }
    if (action === "rally") {
      if (parsed.args.sector !== undefined || parsed.args.target !== undefined) {
        return fail("SYNTAX");
      }
      if (registry.totalUpkeep() + 2 > world.supply) {
        return fail("SUPPLY");
      }
      record();
      unit.power += 10;
      unit.upkeep += 2;
      unit.status = GARRISON;
      world.tick += 1;
      const left = world.supply - registry.totalUpkeep();
      return { ok: true, lines: [
        `OK ORDER id=${uid} action=rally power=${unit.power} upkeep=${unit.upkeep} ` +
        `supply_left=${left} tick=${world.tick}`,
      ] };
    }
    if (action === "disband") {
      if (parsed.args.sector !== undefined || parsed.args.target !== undefined) {
        return fail("SYNTAX");
      }
      record();
      registry.remove(uid);
      world.tick += 1;
      return { ok: true, lines: [
        `OK ORDER id=${uid} action=disband removed=1 units=${registry.count()} tick=${world.tick}`,
      ] };
    }
    if (parsed.args.target === undefined || parsed.args.sector !== undefined) {
      return fail("SYNTAX");
    }
    const targetId = parsed.args.target;
    if (!validId(targetId) || targetId === uid) {
      return fail("BAD_ARG");
    }
    const target = registry.get(targetId);
    if (target === undefined) {
      return fail("NOT_FOUND");
    }
    record();
    const attackerScore = battleScore(unit, true);
    const defenderScore = battleScore(target, false);
    let winner;
    let loser;
    if (attackerScore >= defenderScore) {
      winner = unit;
      loser = target;
      const sector = target.sector;
      registry.remove(target.uid);
      afterBattle(winner, loser);
      winner.sector = sector;
    } else {
      winner = target;
      loser = unit;
      registry.remove(unit.uid);
      afterBattle(winner, loser);
    }
    world.tick += 1;
    return { ok: true, lines: [
      `OK ORDER id=${uid} action=assault winner=${winner.uid} loser=${loser.uid} ` +
      `power=${winner.power} sector=${winner.sector} tick=${world.tick}`,
    ] };
  }

  return { init, deploy, order };
}

module.exports = { createOperations };
