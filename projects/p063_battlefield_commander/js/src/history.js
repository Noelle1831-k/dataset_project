"use strict";

const { MAX_HISTORY } = require("./store");

function snapshotState(state) {
  const units = {};
  for (const unitId of Object.keys(state.units)) {
    units[unitId] = Object.assign({}, state.units[unitId]);
  }
  return {
    initialized: state.initialized, gold: state.gold, supply: state.supply,
    morale: state.morale, turn: state.turn, battles: state.battles,
    wins: state.wins, losses: state.losses, units: units
  };
}

function pushSnapshot(state) {
  if (state.history.length >= MAX_HISTORY) {
    state.history.shift();
  }
  state.history.push(snapshotState(state));
}

function applySnapshot(state, snap) {
  state.initialized = snap.initialized;
  state.gold = snap.gold;
  state.supply = snap.supply;
  state.morale = snap.morale;
  state.turn = snap.turn;
  state.battles = snap.battles;
  state.wins = snap.wins;
  state.losses = snap.losses;
  const units = {};
  for (const unitId of Object.keys(snap.units)) {
    units[unitId] = Object.assign({}, snap.units[unitId]);
  }
  state.units = units;
}

function undo(state, count) {
  if (state.history.length === 0) {
    return "ERR E_NOHISTORY";
  }
  let take = count;
  if (take > state.history.length) {
    take = state.history.length;
  }
  const target = state.history[state.history.length - take];
  applySnapshot(state, target);
  state.history.splice(state.history.length - take, take);
  return "OK UNDO " + take + " " + state.turn;
}

module.exports = { snapshotState, pushSnapshot, applySnapshot, undo };
