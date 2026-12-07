"use strict";

const { CommandError, parseId, parseUint, rejectExtra, requireKeys } = require("./lexer");
const { THREAT_KINDS, STATUS_FALLEN, createHero, heroFloor, heroRoom, isAlive } = require("./domain");

function createEngine(registry, journal) {
  function record(op) {
    journal.record(op, registry.snapshot());
  }

  function liveHero(params) {
    requireKeys(params, ["id"]);
    const heroId = parseId(params.id);
    const hero = registry.find(heroId);
    if (hero === null) {
      throw new CommandError("NO_HERO");
    }
    if (!isAlive(hero)) {
      throw new CommandError("HERO_FALLEN");
    }
    return hero;
  }

  function register(params) {
    requireKeys(params, ["id", "hp", "power", "armor"]);
    rejectExtra(params, ["id", "hp", "power", "armor", "cell"]);
    const heroId = parseId(params.id);
    if (registry.has(heroId)) {
      throw new CommandError("DUP_ID");
    }
    const hp = parseUint(params.hp, 1, 999);
    const power = parseUint(params.power, 1, 999);
    const armor = parseUint(params.armor, 0, 999);
    const cell = "cell" in params ? parseUint(params.cell, 0, 99) : 0;
    record("REGISTER");
    registry.add(createHero({ id: heroId, hp, power, armor, cell }));
    return [`OK REGISTER id=${heroId} cell=${cell} hp=${hp}`];
  }

  function move(params) {
    requireKeys(params, ["id", "dir", "steps"]);
    rejectExtra(params, ["id", "dir", "steps"]);
    const hero = liveHero(params);
    const direction = params.dir.toUpperCase();
    if (!["N", "S", "E", "W"].includes(direction)) {
      throw new CommandError("BAD_ARG");
    }
    const steps = parseUint(params.steps, 1, 9);
    let floor = heroFloor(hero);
    let room = heroRoom(hero);
    if (direction === "N") {
      floor -= steps;
    } else if (direction === "S") {
      floor += steps;
    } else if (direction === "W") {
      room -= steps;
    } else {
      room += steps;
    }
    if (floor < 0 || floor >= 10 || room < 0 || room >= 10) {
      throw new CommandError("WALL");
    }
    record("MOVE");
    hero.cell = floor * 10 + room;
    hero.moves += 1;
    return [`OK MOVE id=${hero.id} cell=${hero.cell} floor=${floor} room=${room}`];
  }

  function engage(params) {
    requireKeys(params, ["id", "threat", "kind"]);
    rejectExtra(params, ["id", "threat", "kind"]);
    const hero = liveHero(params);
    const threat = parseUint(params.threat, 1, 99);
    const kind = params.kind.toLowerCase();
    if (!Object.prototype.hasOwnProperty.call(THREAT_KINDS, kind)) {
      throw new CommandError("BAD_ARG");
    }
    let damage = Math.floor((threat * THREAT_KINDS[kind]) / 10000) - hero.armor;
    if (damage < 1) {
      damage = 1;
    }
    record("ENGAGE");
    hero.hp = Math.max(0, hero.hp - damage);
    hero.kills += 1;
    hero.score += threat * 10 + hero.power;
    if (hero.hp === 0) {
      hero.status = STATUS_FALLEN;
    }
    return [
      `OK ENGAGE id=${hero.id} damage=${damage} hp=${hero.hp} kills=${hero.kills} ` +
        `score=${hero.score} status=${hero.status}`,
    ];
  }

  function upgrade(params) {
    requireKeys(params, ["id", "power", "armor"]);
    rejectExtra(params, ["id", "power", "armor"]);
    const hero = liveHero(params);
    const powerDelta = parseUint(params.power, 0, 50);
    const armorDelta = parseUint(params.armor, 0, 50);
    if (powerDelta + armorDelta < 1) {
      throw new CommandError("BAD_ARG");
    }
    const cost = powerDelta * 3 + armorDelta * 2;
    if (hero.score < cost) {
      throw new CommandError("INSUFFICIENT");
    }
    record("UPGRADE");
    hero.power = Math.min(999, hero.power + powerDelta);
    hero.armor = Math.min(999, hero.armor + armorDelta);
    hero.score -= cost;
    return [`OK UPGRADE id=${hero.id} power=${hero.power} armor=${hero.armor} score=${hero.score}`];
  }

  return { register, move, engage, upgrade };
}

module.exports = { createEngine };
