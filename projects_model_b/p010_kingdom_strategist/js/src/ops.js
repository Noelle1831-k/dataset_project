"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function success(line) {
  return { ok: true, lines: line === null ? [] : [line], stop: false };
}

function failure(code) {
  return { ok: false, lines: [`ERR ${code}`], stop: false };
}

function createOperations(registry, journal) {
  function found(args) {
    const missing = lexer.requireKeys(args, [
      "id",
      "name",
      "terrain",
      "grain",
      "gold",
      "troops",
    ]);
    if (missing !== null) {
      return failure(missing);
    }
    const grain = lexer.nonnegative(args, "grain");
    const gold = lexer.nonnegative(args, "gold");
    const troops = lexer.positive(args, "troops");
    if (grain === null || gold === null || troops === null) {
      return failure("SYNTAX");
    }
    if (!Object.prototype.hasOwnProperty.call(domain.TERRAIN, args.terrain)) {
      return failure("TERRAIN");
    }
    if (!domain.validWord(args.id)) {
      return failure("ID");
    }
    if (!domain.validWord(args.name)) {
      return failure("NAME");
    }
    if (registry.has(args.id)) {
      return failure("EXISTS");
    }
    const kingdom = domain.makeKingdom(
      args.id,
      args.name,
      args.terrain,
      grain,
      gold,
      troops
    );
    journal.record("FOUND", registry.snapshot());
    registry.add(kingdom);
    return success(
      `FOUND id=${kingdom.kid} terrain=${kingdom.terrain} status=${kingdom.status}`
    );
  }

  function develop(args) {
    const missing = lexer.requireKeys(args, ["id", "sector", "amount"]);
    if (missing !== null) {
      return failure(missing);
    }
    const kingdom = registry.get(args.id);
    if (kingdom === undefined) {
      return failure("NOTFOUND");
    }
    if (!domain.SECTORS.includes(args.sector)) {
      return failure("SECTOR");
    }
    const amount = lexer.positive(args, "amount", 10);
    if (amount === null) {
      return failure("SYNTAX");
    }
    if (kingdom.status !== domain.ACTIVE) {
      return failure("STATE");
    }
    const goldCost = amount * 25;
    const grainCost = amount * 10;
    if (kingdom.gold < goldCost || kingdom.grain < grainCost) {
      return failure("RESOURCE");
    }
    journal.record("DEVELOP", registry.snapshot());
    kingdom.gold -= goldCost;
    kingdom.grain -= grainCost;
    kingdom[args.sector] += amount;
    return success(
      `DEVELOP id=${kingdom.kid} sector=${args.sector} ` +
        `level=${kingdom[args.sector]} grain=${kingdom.grain} gold=${kingdom.gold}`
    );
  }

  function recruit(args) {
    const missing = lexer.requireKeys(args, ["id", "amount"]);
    if (missing !== null) {
      return failure(missing);
    }
    const kingdom = registry.get(args.id);
    if (kingdom === undefined) {
      return failure("NOTFOUND");
    }
    const amount = lexer.positive(args, "amount", 50);
    if (amount === null) {
      return failure("SYNTAX");
    }
    if (kingdom.status !== domain.ACTIVE) {
      return failure("STATE");
    }
    const goldCost = amount * 12;
    const grainCost = amount * 6;
    if (kingdom.gold < goldCost || kingdom.grain < grainCost) {
      return failure("RESOURCE");
    }
    journal.record("RECRUIT", registry.snapshot());
    kingdom.gold -= goldCost;
    kingdom.grain -= grainCost;
    kingdom.troops += amount;
    return success(
      `RECRUIT id=${kingdom.kid} troops=${kingdom.troops} ` +
        `grain=${kingdom.grain} gold=${kingdom.gold}`
    );
  }

  function march(args) {
    const missing = lexer.requireKeys(args, [
      "attacker",
      "defender",
      "troops",
    ]);
    if (missing !== null) {
      return failure(missing);
    }
    const sent = lexer.positive(args, "troops");
    if (sent === null) {
      return failure("SYNTAX");
    }
    const attacker = registry.get(args.attacker);
    const defender = registry.get(args.defender);
    if (attacker === undefined || defender === undefined) {
      return failure("NOTFOUND");
    }
    if (attacker.kid === defender.kid) {
      return failure("BAD_TARGET");
    }
    if (
      attacker.status !== domain.ACTIVE ||
      defender.status !== domain.ACTIVE
    ) {
      return failure("STATE");
    }
    if (sent > attacker.troops) {
      return failure("TROOPS");
    }
    if (sent <= 0) {
      return failure("SYNTAX");
    }
    journal.record("MARCH", registry.snapshot());
    const attackPower =
      sent *
      (attacker.morale +
        attacker.barracks * 6 +
        domain.TERRAIN[attacker.terrain][0] * 10);
    const defensePower =
      defender.troops *
      (defender.morale +
        defender.walls * 8 +
        domain.TERRAIN[defender.terrain][1] * 10);
    let result;
    let attackerLosses;
    let defenderLosses;
    let loot = 0;
    if (attackPower > defensePower) {
      result = "WIN";
      defenderLosses = Math.min(defender.troops, Math.floor(sent / 2) + 8);
      attackerLosses = Math.min(sent, Math.floor(defender.troops / 4) + 3);
      loot = Math.min(defender.gold, defenderLosses * 4 + 5);
      defender.gold -= loot;
      attacker.gold += loot;
      attacker.wins += 1;
      defender.losses += 1;
      attacker.morale = Math.min(100, attacker.morale + 4);
      defender.morale = Math.max(0, defender.morale - 6);
    } else {
      result = "LOSS";
      attackerLosses = Math.min(sent, Math.floor(defender.troops / 3) + 6);
      defenderLosses = Math.min(defender.troops, Math.floor(sent / 4) + 2);
      attacker.losses += 1;
      defender.wins += 1;
      attacker.morale = Math.max(0, attacker.morale - 8);
      defender.morale = Math.min(100, defender.morale + 3);
    }
    attacker.troops -= attackerLosses;
    defender.troops -= defenderLosses;
    if (attacker.troops === 0) {
      attacker.status = domain.FALLEN;
    }
    if (defender.troops === 0) {
      defender.status = domain.FALLEN;
    }
    return success(
      `BATTLE attacker=${attacker.kid} defender=${defender.kid} ` +
        `result=${result} attacker_losses=${attackerLosses} ` +
        `defender_losses=${defenderLosses} loot=${loot} ` +
        `attacker_troops=${attacker.troops} defender_troops=${defender.troops} ` +
        `attacker_status=${attacker.status} defender_status=${defender.status}`
    );
  }

  return {
    found,
    develop,
    recruit,
    march,
  };
}

module.exports = { createOperations };
