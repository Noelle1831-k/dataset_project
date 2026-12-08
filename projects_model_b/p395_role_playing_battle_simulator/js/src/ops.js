"use strict";

const { SKILLS, SIDES, ROLES, MAX_ENERGY, makeUnit, isDown, label, roleBonus, effectivePower, applyDamage, applyHeal } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { InputError } = require("./lexer");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = { registry, journal, ready: false, teamA: "BLUE", teamB: "RED", tick: 0 };

  engine.init = function init(teamA, teamB) {
    registry.reset();
    journal.clear();
    engine.ready = true;
    engine.teamA = teamA;
    engine.teamB = teamB;
    engine.tick = 0;
    return `OK INIT a=${teamA} b=${teamB} tick=0`;
  };

  engine.register = function register(uid, side, role, hp, atk, defense, spd) {
    if (!engine.ready) throw new InputError("STATE");
    if (!registry.add(makeUnit(uid, side, role, hp, atk, defense, spd))) throw new InputError("DUPLICATE");
    return `OK REGISTER id=${uid} side=${side} role=${role} hp=${hp}`;
  };

  engine.act = function act(actorId, targetId, skill) {
    if (!engine.ready) throw new InputError("STATE");
    const actor = registry.get(actorId);
    const target = registry.get(targetId);
    if (!actor || !target) throw new InputError("NOT_FOUND");
    if (isDown(actor)) throw new InputError("POLICY");
    let damage = 0;
    let healed = 0;
    if (skill === "guard") {
      if (actorId !== targetId) throw new InputError("TARGET");
      actor.guard = 1;
    } else if (skill === "heal") {
      if (isDown(target) || target.side !== actor.side) throw new InputError("POLICY");
      const amount = Math.max(1, Math.floor(Math.floor(actor.atk * (100 + roleBonus(actor)) / 100) * 140 / 100));
      healed = applyHeal(target, amount);
    } else {
      if (isDown(target)) throw new InputError("TARGET");
      if (skill === "heavy" && actor.energy < 40) throw new InputError("POLICY");
      damage = applyDamage(target, effectivePower(actor, skill));
    }
    if (skill === "heavy") actor.energy = Math.max(0, actor.energy - 40);
    else actor.energy = Math.min(MAX_ENERGY, actor.energy + { strike: 20, guard: 30, heal: 25 }[skill]);
    journal.record(engine.tick, registry.snapshot());
    engine.tick += 1;
    return `OK ACT tick=${engine.tick} actor=${actorId} target=${targetId} skill=${skill} damage=${damage} heal=${healed} hp=${target.hp} status=${label(target)} winner=${engine.winner()}`;
  };

  engine.undo = function undo() {
    const frame = journal.undo();
    if (!frame) throw new InputError("EMPTY");
    engine.tick = frame.tick;
    registry.restore(frame.units);
    return `OK UNDO tick=${engine.tick}`;
  };

  engine.winner = function winner() {
    const alive = registry.activeBySide();
    if (alive.A > 0 && alive.B > 0) return "NONE";
    if (alive.A > 0) return "A";
    if (alive.B > 0) return "B";
    return "DRAW";
  };

  engine.statusLine = function statusLine() {
    const alive = registry.activeBySide();
    return `STATE tick=${engine.tick} units=${registry.count()} activeA=${alive.A} activeB=${alive.B} winner=${engine.winner()} journal=${journal.depth()}`;
  };

  engine.unitLines = function unitLines() {
    return registry.all().map((unit) => `UNIT id=${unit.uid} side=${unit.side} role=${unit.role} hp=${unit.hp}/${unit.maxHp} energy=${unit.energy} guard=${unit.guard} status=${label(unit)}`);
  };

  return engine;
}

module.exports = { createEngine };
