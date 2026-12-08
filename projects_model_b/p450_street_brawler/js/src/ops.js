"use strict";
// Stateful combat operations and journaled mutation policies.
const lexer = require("./lexer");
const domain = require("./domain");
const search = require("./search");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createOperations() {
  const registry = createRegistry();
  const journal = createJournal();
  let config = { rounds: 3, maxhp: 100, combo: 2 };
  let ready = false;

  function snapshot() {
    return { config: { ...config }, fighters: registry.snapshot() };
  }

  function commit() {
    return journal.commit(snapshot());
  }

  function init(args) {
    lexer.requireKeys(args, ["rounds", "maxhp", "combo"], []);
    const rounds = lexer.readInt(args, "rounds", 1, 20, 3);
    const maxhp = lexer.readInt(args, "maxhp", 10, 500, 100);
    const combo = lexer.readInt(args, "combo", 1, 5, 2);
    config = { rounds, maxhp, combo };
    registry.reset();
    ready = true;
    const revision = journal.reset(snapshot());
    return [`OK INIT rounds=${rounds} maxhp=${maxhp} combo=${combo} revision=${revision}`];
  }

  function spawn(args) {
    lexer.requireKeys(args, ["id", "hp", "atk"], ["id", "atk"]);
    const id = lexer.readText(args, "id", undefined);
    if (!lexer.validId(id)) throw new lexer.CommandError("BAD_ARG", "id");
    const attack = lexer.readInt(args, "atk", 1, 100, undefined);
    const hp = lexer.readInt(args, "hp", 1, 500, config.maxhp);
    if (registry.find(id) !== null) throw new lexer.CommandError("EXISTS");
    registry.add(domain.createFighter(id, hp, config.maxhp, attack));
    const revision = commit();
    return [`OK SPAWN id=${id} hp=${hp} atk=${attack} revision=${revision}`];
  }

  function resolvePair(args) {
    const attackerId = lexer.readText(args, "attacker", undefined);
    const targetId = lexer.readText(args, "target", undefined);
    const attacker = registry.find(attackerId);
    const target = registry.find(targetId);
    if (attacker === null || target === null) throw new lexer.CommandError("NOT_FOUND");
    if (attackerId === targetId) throw new lexer.CommandError("STATE", "same_fighter");
    if (!domain.active(attacker) || !domain.active(target)) {
      throw new lexer.CommandError("STATE", "knocked_out");
    }
    return [attacker, target];
  }

  function strike(args) {
    lexer.requireKeys(args, ["attacker", "target", "power", "combo"],
      ["attacker", "target", "power", "combo"]);
    const [attacker, target] = resolvePair(args);
    const power = lexer.readInt(args, "power", 0, 200, undefined);
    const combo = lexer.readInt(args, "combo", 1, 5, undefined);
    let damage = Math.floor((power * (100 + combo * 20)) / 100);
    damage = Math.floor(damage / domain.applyStance(target));
    domain.applyDamage(attacker, target, damage);
    attacker.meter = Math.min(domain.MAX_METER, attacker.meter + combo * 10);
    const loud = combo >= config.combo ? "yes" : "no";
    const revision = commit();
    return [`OK STRIKE attacker=${attacker.id} target=${target.id} damage=${damage} ` +
      `hp=${target.hp} combo=${loud} meter=${attacker.meter} ` +
      `score=${attacker.score} revision=${revision}`];
  }

  function guard(args) {
    lexer.requireKeys(args, ["id", "mode"], ["id", "mode"]);
    const id = lexer.readText(args, "id", undefined);
    const fighter = registry.find(id);
    if (fighter === null) throw new lexer.CommandError("NOT_FOUND");
    if (!domain.active(fighter)) throw new lexer.CommandError("STATE", "knocked_out");
    let mode;
    try {
      mode = domain.normalizeGuard(lexer.readText(args, "mode", undefined));
    } catch (error) {
      throw new lexer.CommandError("BAD_ARG", "mode");
    }
    fighter.guard = mode;
    const revision = commit();
    return [`OK GUARD id=${id} mode=${mode} revision=${revision}`];
  }

  function special(args) {
    lexer.requireKeys(args, ["attacker", "target"], ["attacker", "target"]);
    const [attacker, target] = resolvePair(args);
    if (attacker.meter < domain.MAX_METER) throw new lexer.CommandError("METER");
    let damage = attacker.attack * 3 + 25;
    damage = Math.floor(damage / domain.applyStance(target));
    attacker.meter = 0;
    domain.applyDamage(attacker, target, damage);
    const revision = commit();
    return [`OK SPECIAL attacker=${attacker.id} target=${target.id} damage=${damage} ` +
      `hp=${target.hp} meter=0 score=${attacker.score} revision=${revision}`];
  }

  function undo(args) {
    lexer.requireKeys(args, ["steps"], ["steps"]);
    const steps = lexer.readInt(args, "steps", 1, 1599, undefined);
    const restored = journal.undo(steps);
    if (restored === null) throw new lexer.CommandError("RANGE");
    config = { ...restored.config };
    registry.restore(restored.fighters);
    return [`OK UNDO steps=${steps} revision=${journal.revision()} ` +
      `fighters=${registry.count()}`];
  }

  function execute(parsed) {
    const { command, args } = parsed;
    if (command === "INIT") return init(args);
    if (!ready) throw new lexer.CommandError("NOT_READY");
    if (command === "SPAWN") return spawn(args);
    if (command === "STRIKE") return strike(args);
    if (command === "GUARD") return guard(args);
    if (command === "SPECIAL") return special(args);
    if (command === "REPORT") return search.report(registry, args);
    if (command === "UNDO") return undo(args);
    throw new lexer.CommandError("UNKNOWN_CMD");
  }

  return { execute, registry, journal };
}

module.exports = { createOperations };
