"use strict";
// Stateful rules for spawning, firing, shielding, and ticking.

const { createEnemy, isActive, BARRIER_LIMIT, CHARGE_LIMIT, HULL_LIMIT } = require("./domain");
const { createRegistry } = require("./registry");

function spawn(state, ident, hp, armor, lane, speed) {
  if (!isActive(state)) return { error: "ERR STATE arena unavailable", lines: [] };
  const enemy = createEnemy(ident, hp, armor, lane, speed);
  const err = createRegistry(state).add(enemy);
  if (err) return { error: err, lines: [] };
  return { error: null, lines: [`OK SPAWN id=${ident} hp=${hp} armor=${armor} lane=${lane} distance=${enemy.distance}`] };
}

function fire(state, ident, power, focus) {
  if (!isActive(state)) return { error: "ERR STATE arena unavailable", lines: [] };
  const registry = createRegistry(state);
  const enemy = registry.get(ident);
  if (!enemy) return { error: "ERR NOT_FOUND id=" + ident, lines: [] };
  state.shots += 1;
  const damage = state.laser * 2 + power + (focus ? 4 : 0) - enemy.armor;
  if (damage <= 0) return { error: null, lines: [`MISS id=${ident} damage=0 hp=${enemy.hp}`] };
  state.hits += 1;
  const applied = Math.min(damage, enemy.hp);
  state.damage += applied;
  enemy.hp -= damage;
  if (enemy.hp > 0) return { error: null, lines: [`HIT id=${ident} damage=${damage} hp=${enemy.hp}`] };
  registry.remove(ident);
  state.kills += 1;
  state.salvage += 1;
  state.score += enemy.maxHp + enemy.armor * 2 + enemy.speed * 4;
  state.laser = Math.min(5, 1 + Math.floor(state.kills / 3));
  state.shieldLevel = Math.min(3, 1 + Math.floor(state.kills / 5));
  return { error: null, lines: [`KILL id=${ident} damage=${damage} score=${state.score} laser=${state.laser} shield=${state.shieldLevel}`] };
}

function shield(state, mode, amount) {
  if (!isActive(state)) return { error: "ERR STATE arena unavailable", lines: [] };
  if (mode === "RAISE") {
    state.barrier = Math.min(BARRIER_LIMIT, state.barrier + amount);
    return { error: null, lines: [`OK SHIELD mode=RAISE barrier=${state.barrier}`] };
  }
  if (mode === "DEFLECT") {
    state.charges = Math.min(CHARGE_LIMIT, state.charges + amount);
    return { error: null, lines: [`OK SHIELD mode=DEFLECT charges=${state.charges}`] };
  }
  const repaired = Math.min(amount, Math.floor(state.barrier / 2), HULL_LIMIT - state.hull);
  if (repaired <= 0) return { error: "ERR RESOURCE recharge unavailable", lines: [] };
  state.barrier -= repaired * 2;
  state.hull += repaired;
  return { error: null, lines: [`OK SHIELD mode=RECHARGE hull=${state.hull} barrier=${state.barrier} repaired=${repaired}`] };
}

function tick(state, count) {
  if (!isActive(state)) return { error: "ERR STATE arena unavailable", lines: [] };
  const events = [];
  let processed = 0;
  while (processed < count && !state.gameOver) {
    processed += 1;
    state.tick += 1;
    const registry = createRegistry(state);
    const ordered = registry.ordered();
    for (const enemy of ordered) enemy.distance = Math.max(0, enemy.distance - enemy.speed);
    for (const enemy of ordered) {
      if (enemy.distance !== 0) continue;
      registry.remove(enemy.ident);
      if (state.charges > 0) {
        state.charges -= 1;
        state.deflects += 1;
        events.push(`EVENT DEFLECT id=${enemy.ident} tick=${state.tick}`);
      } else {
        const raw = state.difficulty + enemy.armor + enemy.speed;
        const absorbed = Math.min(state.barrier, raw);
        state.barrier -= absorbed;
        state.hull = Math.max(0, state.hull - (raw - absorbed));
        state.breaches += 1;
        state.score = Math.max(0, state.score - 10);
        events.push(`EVENT BREACH id=${enemy.ident} damage=${raw} absorbed=${absorbed} hull=${state.hull}`);
      }
    }
    state.barrier = Math.min(BARRIER_LIMIT, state.barrier + state.shieldLevel);
    if (state.hull === 0) state.gameOver = true;
  }
  const status = state.gameOver ? "DOWN" : "ACTIVE";
  events.push(`OK TICK ticks=${processed} tick=${state.tick} hull=${state.hull} barrier=${state.barrier} enemies=${state.enemies.length} game=${status}`);
  return { error: null, lines: events };
}

module.exports = { spawn, fire, shield, tick };
