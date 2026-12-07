"use strict";

const { ACTIVE, KIA, applyDamage, createUnit } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createEngine() {
  const registry = createRegistry(64);
  const journal = createJournal();

  function init(capacity) {
    registry.reset(capacity);
    journal.clear();
    return { ok: true, code: "", lines: ["OK INIT capacity=" + capacity + " count=0"] };
  }

  function register(eid, role, hp, atk) {
    if (registry.getUnit(eid) !== undefined) {
      return { ok: false, code: "DUP_ID", lines: [] };
    }
    const unit = createUnit(eid, role, hp, atk);
    if (unit === null) {
      return { ok: false, code: "BAD_VALUE", lines: [] };
    }
    if (registry.count() >= registry.capacityValue()) {
      return { ok: false, code: "FULL", lines: [] };
    }
    journal.record(registry);
    registry.addUnit(unit);
    return { ok: true, code: "", lines: [
      "OK REGISTER id=" + eid + " role=" + role + " hp=" + hp + " atk=" + atk
    ] };
  }

  function engage(attackerId, targetId, power) {
    if (attackerId === targetId) {
      return { ok: false, code: "SAME_ID", lines: [] };
    }
    const attacker = registry.getUnit(attackerId);
    const target = registry.getUnit(targetId);
    if (attacker === undefined || target === undefined) {
      return { ok: false, code: "NOT_FOUND", lines: [] };
    }
    if (attacker.status !== ACTIVE) {
      return { ok: false, code: "KIA", lines: [] };
    }
    if (target.status !== ACTIVE) {
      return { ok: false, code: "TARGET_DOWN", lines: [] };
    }
    journal.record(registry);
    const damage = attacker.atk + power;
    applyDamage(target, damage);
    if (target.status === KIA) {
      attacker.kills += 1;
    }
    return { ok: true, code: "", lines: [
      "HIT attacker=" + attackerId + " target=" + targetId + " damage=" + damage +
      " hp=" + target.hp + " status=" + target.status
    ] };
  }

  function remove(eid) {
    if (registry.getUnit(eid) === undefined) {
      return { ok: false, code: "NOT_FOUND", lines: [] };
    }
    journal.record(registry);
    registry.removeUnit(eid);
    return { ok: true, code: "", lines: ["OK REMOVE id=" + eid] };
  }

  function rollback(steps) {
    const actual = journal.undo(registry, steps);
    return { ok: true, code: "", lines: ["OK ROLLBACK undone=" + actual +
      " journal=" + journal.remaining() + " count=" + registry.count()] };
  }

  return { registry, journal, init, register, engage, remove, rollback };
}

module.exports = { createEngine };
