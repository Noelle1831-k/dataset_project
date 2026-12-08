"use strict";

const { STANCE_FACTOR, TERRAIN_FACTOR, clamp, createSquad, stateSnapshot } = require("./domain");

function createOps(state, registry, journal) {
  function record(kind) {
    journal.record(kind, stateSnapshot(state), registry.snapshot());
  }

  function initialize(terrain, supplies, morale) {
    state.terrain = terrain;
    state.supplies = supplies;
    state.morale = morale;
    state.initialized = true;
    state.battles = 0;
    state.wins = 0;
    state.losses = 0;
    registry.clear();
    journal.clear();
    return { ok: true, code: "", data: { terrain, supplies, morale } };
  }

  function register(sid, unit, strength, sector, stance) {
    if (registry.get(sid) !== undefined) return { ok: false, code: "DUPLICATE", data: {} };
    record("REGISTER");
    registry.add(createSquad(sid, unit, strength, sector, stance));
    return { ok: true, code: "", data: { id: sid, type: unit, strength, sector,
      stance, total: registry.total() } };
  }

  function update(sid, changes) {
    const squad = registry.get(sid);
    if (squad === undefined) return { ok: false, code: "NOT_FOUND", data: {} };
    record("UPDATE");
    if ("strength" in changes) squad.strength = changes.strength;
    if ("sector" in changes) squad.sector = changes.sector;
    if ("stance" in changes) squad.stance = changes.stance;
    return { ok: true, code: "", data: { id: squad.sid, strength: squad.strength,
      sector: squad.sector, stance: squad.stance, total: registry.total() } };
  }

  function engage(sector, enemy) {
    const engaged = registry.inSector(sector);
    if (engaged.length === 0) return { ok: false, code: "EMPTY", data: {} };
    const cost = engaged.length * 5 + Math.floor(enemy / 100);
    if (cost > state.supplies) return { ok: false, code: "SUPPLIES", data: {} };
    record("ENGAGE");
    let stanceSum = 0;
    for (const squad of engaged) stanceSum += squad.strength * STANCE_FACTOR[squad.stance];
    let force = Math.floor(stanceSum * TERRAIN_FACTOR[state.terrain] / 100000000);
    force += state.morale * 3 + Math.floor(state.supplies / 20);
    const power = enemy * 10;
    let result;
    let rate;
    if (force > power) {
      result = "victory";
      rate = 1500 + Math.floor(power * 4000 / Math.max(force, 1));
    } else if (force < power) {
      result = "defeat";
      rate = 5000 + Math.floor(force * 3000 / power);
    } else {
      result = "draw";
      rate = 2500;
    }
    let casualties = 0;
    let routed = 0;
    for (const squad of engaged) {
      let loss = Math.floor(squad.strength * rate / 10000);
      if (squad.strength > 0 && loss === 0) loss = 1;
      loss = Math.min(loss, squad.strength);
      squad.strength -= loss;
      casualties += loss;
      if (squad.strength === 0) routed += 1;
      squad.battles += 1;
      if (result === "victory") squad.wins += 1;
      else if (result === "defeat") squad.losses += 1;
    }
    state.supplies -= cost;
    state.battles += 1;
    if (result === "victory") {
      state.wins += 1;
      state.morale = clamp(state.morale + 4, 0, 100);
    } else if (result === "defeat") {
      state.losses += 1;
      state.morale = clamp(state.morale - 6, 0, 100);
    }
    return { ok: true, code: "", data: { sector, enemy, result, force,
      enemy_power: power, casualties, routed, supplies: state.supplies,
      morale: state.morale, battles: state.battles } };
  }

  function rollback(steps) {
    const snapshot = journal.replay(steps);
    if (snapshot === undefined) return { ok: false, code: "RANGE", data: {} };
    for (const key of Object.keys(snapshot.state)) state[key] = snapshot.state[key];
    registry.restore(snapshot.squads);
    return { ok: true, code: "", data: { steps, depth: journal.depth(),
      total: registry.total(), supplies: state.supplies, morale: state.morale } };
  }

  return { initialize, register, update, engage, rollback };
}

module.exports = { createOps };
