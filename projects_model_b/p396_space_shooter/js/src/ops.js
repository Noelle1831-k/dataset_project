"use strict";

const { decodeInt, decodeWord, requireKeys } = require("./lexer");
const { MAX_STAT, buildEnemy, buildShip, killReward, validKind } = require("./domain");

function createEngine(registry, journal) {
  function init(fields) {
    const bad = requireKeys(fields, ["power", "hull", "shield"]);
    if (bad) return [`ERR ${bad}`];
    const power = decodeInt(fields.power);
    const hull = decodeInt(fields.hull);
    const shield = decodeInt(fields.shield);
    if (power === null || hull === null || shield === null) return ["ERR TYPE"];
    if (power < 1 || power > 100 || hull < 1 || hull > 100 || shield < 0 || shield > 100) {
      return ["ERR RANGE"];
    }
    journal.clear();
    registry.reset(buildShip(power, hull, shield));
    return [`OK INIT power=${power} hull=${hull} shield=${shield} fuel=100`];
  }

  function spawn(fields) {
    const bad = requireKeys(fields, ["id", "type", "x", "y", "hp"]);
    if (bad) return [`ERR ${bad}`];
    const ident = decodeWord(fields.id);
    const kind = fields.type.toLowerCase();
    const x = decodeInt(fields.x);
    const y = decodeInt(fields.y);
    const hp = decodeInt(fields.hp);
    if (ident === null || x === null || y === null || hp === null || !validKind(kind)) {
      return ["ERR TYPE"];
    }
    if (x < 0 || x > 1000 || y < 0 || y > 1000 || hp < 1 || hp > 500) {
      return ["ERR RANGE"];
    }
    if (registry.lookup(ident) !== undefined) return ["ERR EXISTS"];
    journal.record(registry.snapshot());
    registry.register(buildEnemy(ident, kind, x, y, hp));
    return [`OK SPAWN id=${ident} type=${kind} active=${registry.activeEnemies().length}`];
  }

  function fire(fields) {
    const bad = requireKeys(fields, ["id", "damage"]);
    if (bad) return [`ERR ${bad}`];
    const ident = decodeWord(fields.id);
    const damage = decodeInt(fields.damage);
    if (ident === null || damage === null) return ["ERR TYPE"];
    if (damage < 1 || damage > 100) return ["ERR RANGE"];
    const enemy = registry.lookup(ident);
    if (enemy === undefined) return ["ERR NOT_FOUND"];
    if (enemy.status !== "active") return ["ERR EMPTY"];
    if (damage > registry.ship.power) return ["ERR POWER"];
    journal.record(registry.snapshot());
    enemy.hp = Math.max(0, enemy.hp - damage);
    let outcome = "active";
    if (enemy.hp === 0) {
      enemy.status = "destroyed";
      const reward = killReward(enemy);
      registry.ship.score += reward.points;
      registry.ship.credits += reward.credits;
      registry.ship.kills += 1;
      outcome = "destroyed";
    }
    return [`OK FIRE id=${ident} damage=${damage} hp=${enemy.hp} status=${outcome}`];
  }

  function move(fields) {
    const bad = requireKeys(fields, ["dx", "dy"]);
    if (bad) return [`ERR ${bad}`];
    const dx = decodeInt(fields.dx);
    const dy = decodeInt(fields.dy);
    if (dx === null || dy === null) return ["ERR TYPE"];
    if (dx < -100 || dx > 100 || dy < -100 || dy > 100) return ["ERR RANGE"];
    const nx = registry.ship.x + dx;
    const ny = registry.ship.y + dy;
    if (nx < 0 || nx > 1000 || ny < 0 || ny > 1000) return ["ERR BOUNDS"];
    const cost = Math.floor((Math.abs(dx) + Math.abs(dy) + 9) / 10);
    if (cost > registry.ship.fuel) return ["ERR FUEL"];
    journal.record(registry.snapshot());
    registry.ship.x = nx;
    registry.ship.y = ny;
    registry.ship.fuel -= cost;
    return [`OK MOVE x=${nx} y=${ny} fuel=${registry.ship.fuel} cost=${cost}`];
  }

  function upgrade(fields) {
    const bad = requireKeys(fields, ["stat", "amount"]);
    if (bad) return [`ERR ${bad}`];
    const stat = fields.stat.toLowerCase();
    const amount = decodeInt(fields.amount);
    if (amount === null || !["power", "hull", "shield"].includes(stat)) return ["ERR TYPE"];
    if (amount < 1 || amount > 10) return ["ERR RANGE"];
    const current = registry.ship[stat];
    if (current + amount > MAX_STAT) return ["ERR CAP"];
    const cost = amount * 8;
    if (registry.ship.credits < cost) return ["ERR CREDITS"];
    journal.record(registry.snapshot());
    registry.ship[stat] = current + amount;
    registry.ship.credits -= cost;
    return [`OK UPGRADE stat=${stat} value=${current + amount} cost=${cost} credits=${registry.ship.credits}`];
  }

  function rollback(fields) {
    const bad = requireKeys(fields, ["steps"]);
    if (bad) return [`ERR ${bad}`];
    const steps = decodeInt(fields.steps);
    if (steps === null) return ["ERR TYPE"];
    if (steps < 1 || steps > 20) return ["ERR RANGE"];
    if (!journal.rollback(registry, steps)) return ["ERR EMPTY"];
    return [`OK ROLLBACK steps=${steps}`];
  }

  return { init, spawn, fire, move, upgrade, rollback };
}

module.exports = { createEngine };
