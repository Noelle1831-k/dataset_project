"use strict";

const {
  validSide, validKind, moveLimit, manhattan, createUnit, damageFor
} = require("./domain");
const { isIdentifier, hasOnly } = require("./lexer");

function createOperations(registry, journal) {
  function init(parsed) {
    if (!hasOnly(parsed, ["width", "height"])) return { line: null, error: "SYNTAX" };
    const width = parsed.integer("width", undefined, 1, 200);
    if (width.error) return { line: null, error: width.error };
    const height = parsed.integer("height", undefined, 1, 200);
    if (height.error) return { line: null, error: height.error };
    if (registry.initialized) return { line: null, error: "STATE" };
    registry.initialize(width.value, height.value);
    journal.reset();
    return { line: `OK INIT width=${width.value} height=${height.value}`, error: null };
  }

  function deploy(parsed) {
    const needed = ["id", "side", "kind", "x", "y", "hp", "atk", "range"];
    if (!hasOnly(parsed, needed)) return { line: null, error: "SYNTAX" };
    if (!registry.initialized) return { line: null, error: "STATE" };
    for (const key of needed) {
      if (!parsed.has(key)) return { line: null, error: "SYNTAX" };
    }
    const id = parsed.value("id");
    if (!isIdentifier(id)) return { line: null, error: "ARG" };
    const side = parsed.value("side");
    const kind = parsed.value("kind");
    if (!validSide(side) || !validKind(kind)) return { line: null, error: "ARG" };
    const x = parsed.integer("x");
    const y = parsed.integer("y");
    if (x.error || y.error) return { line: null, error: x.error || y.error };
    const hp = parsed.integer("hp", undefined, 1, 999);
    const atk = parsed.integer("atk", undefined, 1, 999);
    const range = parsed.integer("range", undefined, 1, 20);
    if (hp.error || atk.error || range.error) {
      return { line: null, error: hp.error || atk.error || range.error };
    }
    if (registry.get(id) !== undefined) return { line: null, error: "DUP" };
    if (registry.isFull()) return { line: null, error: "FULL" };
    if (x.value < 0 || x.value >= registry.width ||
        y.value < 0 || y.value >= registry.height) {
      return { line: null, error: "BOUNDS" };
    }
    if (registry.occupantAt(x.value, y.value, undefined) !== undefined) {
      return { line: null, error: "OCCUPIED" };
    }
    const unit = createUnit(id, side, kind, x.value, y.value, hp.value, atk.value, range.value);
    if (unit === null) return { line: null, error: "ARG" };
    journal.record(registry);
    registry.add(unit);
    return { line: `OK DEPLOY id=${id}`, error: null };
  }

  function move(parsed) {
    if (!hasOnly(parsed, ["id", "x", "y"])) return { line: null, error: "SYNTAX" };
    if (!registry.initialized) return { line: null, error: "STATE" };
    if (!parsed.has("id")) return { line: null, error: "SYNTAX" };
    const unit = registry.get(parsed.value("id"));
    if (unit === undefined) return { line: null, error: "NOT_FOUND" };
    const x = parsed.integer("x");
    const y = parsed.integer("y");
    if (x.error || y.error) return { line: null, error: x.error || y.error };
    if (unit.status !== "active") return { line: null, error: "ARG" };
    if (x.value < 0 || x.value >= registry.width ||
        y.value < 0 || y.value >= registry.height) {
      return { line: null, error: "BOUNDS" };
    }
    if (manhattan(unit.x, unit.y, x.value, y.value) > moveLimit(unit.kind)) {
      return { line: null, error: "ARG" };
    }
    if (registry.occupantAt(x.value, y.value, unit.id) !== undefined) {
      return { line: null, error: "OCCUPIED" };
    }
    journal.record(registry);
    unit.x = x.value;
    unit.y = y.value;
    return { line: `OK MOVE id=${unit.id} x=${unit.x} y=${unit.y}`, error: null };
  }

  function strike(parsed) {
    if (!hasOnly(parsed, ["id", "target"])) return { line: null, error: "SYNTAX" };
    if (!registry.initialized) return { line: null, error: "STATE" };
    if (!parsed.has("id") || !parsed.has("target")) {
      return { line: null, error: "SYNTAX" };
    }
    const attacker = registry.get(parsed.value("id"));
    const target = registry.get(parsed.value("target"));
    if (attacker === undefined || target === undefined) {
      return { line: null, error: "NOT_FOUND" };
    }
    if (attacker.status !== "active" || target.status !== "active" ||
        attacker.side === target.side) return { line: null, error: "ARG" };
    if (manhattan(attacker.x, attacker.y, target.x, target.y) > attacker.range) {
      return { line: null, error: "ARG" };
    }
    const damage = damageFor(attacker, manhattan(attacker.x, attacker.y, target.x, target.y));
    journal.record(registry);
    const applied = Math.min(damage, target.hp);
    target.hp -= applied;
    const totals = registry.totals[attacker.side];
    totals.damage += applied;
    totals.score += applied;
    if (target.hp === 0) {
      target.status = "dead";
      totals.kills += 1;
      totals.score += 25;
    }
    return {
      line: `OK STRIKE ${attacker.id} ${target.id} dmg=${damage} ` +
        `hp=${target.hp} status=${target.status}`,
      error: null
    };
  }

  function rollback(parsed) {
    if (!hasOnly(parsed, ["steps"])) return { line: null, error: "SYNTAX" };
    if (!registry.initialized) return { line: null, error: "STATE" };
    const steps = parsed.integer("steps", 1, 1, 100);
    if (steps.error) return { line: null, error: steps.error };
    if (!journal.rollback(registry, steps.value)) return { line: null, error: "EMPTY" };
    return { line: `OK ROLLBACK steps=${steps.value}`, error: null };
  }

  const handlers = {
    INIT: init, DEPLOY: deploy, MOVE: move, STRIKE: strike, ROLLBACK: rollback
  };

  return {
    handle: function (parsed) {
      if (!Object.prototype.hasOwnProperty.call(handlers, parsed.command)) {
        return { line: null, error: "SYNTAX" };
      }
      return handlers[parsed.command](parsed);
    }
  };
}

module.exports = { createOperations };
