"use strict";

const TERRAIN_FACTOR = { plains: 10000, forest: 9000, hills: 11000, desert: 8000 };
const STANCE_FACTOR = { assault: 12000, defend: 10000, flank: 11500 };
const UNIT_TYPES = ["infantry", "cavalry", "artillery"];
const STANCES = ["assault", "defend", "flank"];

function clamp(value, low, high) {
  if (value < low) return low;
  if (value > high) return high;
  return value;
}

function squadScore(squad) {
  const raw = squad.strength * 10 + squad.wins * 25 - squad.losses * 15;
  return raw > 0 ? raw : 0;
}

function createState() {
  return { terrain: "plains", supplies: 0, morale: 0, initialized: false,
    battles: 0, wins: 0, losses: 0 };
}

function resetState(state, terrain, supplies, morale) {
  state.terrain = terrain;
  state.supplies = supplies;
  state.morale = morale;
  state.initialized = true;
  state.battles = 0;
  state.wins = 0;
  state.losses = 0;
}

function stateSnapshot(state) {
  return { terrain: state.terrain, supplies: state.supplies, morale: state.morale,
    initialized: state.initialized, battles: state.battles, wins: state.wins,
    losses: state.losses };
}

function createSquad(sid, unit, strength, sector, stance) {
  return { sid, unit, strength, sector, stance, wins: 0, losses: 0, battles: 0 };
}

function squadSnapshot(squad) {
  return { id: squad.sid, type: squad.unit, strength: squad.strength,
    sector: squad.sector, stance: squad.stance, wins: squad.wins,
    losses: squad.losses, battles: squad.battles };
}

function restoreSquad(raw) {
  return { sid: raw.id, unit: raw.type, strength: raw.strength,
    sector: raw.sector, stance: raw.stance, wins: raw.wins,
    losses: raw.losses, battles: raw.battles };
}

module.exports = { TERRAIN_FACTOR, STANCE_FACTOR, UNIT_TYPES, STANCES, clamp,
  squadScore, createState, resetState, stateSnapshot, createSquad,
  squadSnapshot, restoreSquad };
