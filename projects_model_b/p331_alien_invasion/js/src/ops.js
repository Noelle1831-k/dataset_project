"use strict";
// Journaled domain mutations and combat policy.
const { resolveDamage } = require("./domain");
const { createRegistry, addContact, findContact, activeContacts } = require("./registry");
const { createJournal, recordFrame, availableFrames, rollbackFrames } = require("./journal");

function createOps() {
  return { state: { base: "", difficulty: 0, revision: 0, score: 0,
    initialized: false, registry: createRegistry() }, journal: createJournal() };
}

function initialize(ops, base, difficulty) {
  ops.state = { base, difficulty, revision: 0, score: 0, initialized: true,
    registry: createRegistry() };
  ops.journal = createJournal();
  return { ok: true, revision: 0 };
}

function deploy(ops, sector, kind, power) {
  recordFrame(ops.journal, ops.state);
  ops.state.revision += 1;
  const alien = addContact(ops.state.registry, sector, kind, power, ops.state.difficulty);
  return { ok: true, alien, revision: ops.state.revision };
}

function strike(ops, ident, weapon) {
  const alien = findContact(ops.state.registry, ident);
  if (!alien) return { ok: false, error: `ERR NOT_FOUND id=${ident}` };
  if (alien.status !== "active") return { ok: false, error: `ERR ALREADY_DOWN id=${ident}` };
  recordFrame(ops.journal, ops.state);
  ops.state.revision += 1;
  const damage = resolveDamage(alien.kind, weapon, ops.state.difficulty);
  alien.hp = Math.max(0, alien.hp - damage);
  let gain = 0;
  if (alien.hp === 0) {
    alien.status = "down";
    gain = alien.reward;
    ops.state.score += gain;
  }
  return { ok: true, alien, damage, gain, total: ops.state.score,
    revision: ops.state.revision };
}

function rollback(ops, steps) {
  const available = availableFrames(ops.journal);
  if (steps > available) {
    return { ok: false, error: `ERR BAD_ROLLBACK steps=${steps} available=${available}` };
  }
  const restored = rollbackFrames(ops.journal, steps);
  if (!restored) return { ok: false, error: `ERR BAD_ROLLBACK steps=${steps}` };
  ops.state = restored;
  return { ok: true, revision: ops.state.revision,
    active: activeContacts(ops.state.registry).length,
    total: ops.state.registry.items.length, score: ops.state.score };
}

module.exports = { createOps, initialize, deploy, strike, rollback };
