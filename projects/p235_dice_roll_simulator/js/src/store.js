"use strict";

const MAX_ROLLS = 200;
const MAX_HISTORY = 128;
const MODULUS = 2147483647;
const MULTIPLIER = 48271;

function newState() {
  return {
    ready: false,
    dice: 0,
    sides: 0,
    seed: 0,
    rng: 1,
    rolls: [],
    nextId: 1,
    history: [],
    actions: [],
    undos: 0,
    actionSeq: 0
  };
}

function resetState(st, dice, sides, seed) {
  st.ready = true;
  st.dice = dice;
  st.sides = sides;
  st.seed = seed;
  st.rng = seed === 0 ? 1 : seed;
  st.rolls = [];
  st.nextId = 1;
  st.history = [];
  st.actions = [];
  st.undos = 0;
  st.actionSeq = 0;
}

function nextValue(st) {
  st.rng = (st.rng * MULTIPLIER) % MODULUS;
  return (st.rng % st.sides) + 1;
}

function findRoll(st, rid) {
  let idx = 0;
  while (idx < st.rolls.length) {
    if (st.rolls[idx].id === rid) {
      return idx;
    }
    idx += 1;
  }
  return -1;
}

function cloneState(st) {
  const rolls = [];
  for (let i = 0; i < st.rolls.length; i += 1) {
    const rec = st.rolls[i];
    rolls.push({
      id: rec.id,
      dice: rec.dice.slice(),
      total: rec.total,
      score: rec.score,
      kind: rec.kind
    });
  }
  return {
    rolls: rolls,
    nextId: st.nextId,
    rng: st.rng,
    actionLen: st.actions.length,
    actionSeq: st.actionSeq
  };
}

function restoreState(st, snap) {
  st.rolls = snap.rolls;
  st.nextId = snap.nextId;
  st.rng = snap.rng;
  st.actions = st.actions.slice(0, snap.actionLen);
  st.actionSeq = snap.actionSeq;
}

module.exports = {
  MAX_ROLLS,
  MAX_HISTORY,
  MODULUS,
  MULTIPLIER,
  newState,
  resetState,
  nextValue,
  findRoll,
  cloneState,
  restoreState
};
