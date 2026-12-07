const MAX_HP = 100;
const MAX_STAMINA = 60;
const MAX_ATK = 50;
const MAX_NINJAS = 64;
const MAX_DUELS = 8;
const GRID = 9;
const HISTORY_DEPTH = 128;
const STANCE_BONUS = { wind: 1, water: 0, fire: 3, shadow: 2 };
const STANCE_SCORE = { wind: 20, water: 10, fire: 30, shadow: 25 };

function createNinja(nid, duel, hp, stamina, atk, stance, seq) {
  return { nid, duel, hp, stamina, atk, stance, seq, x: 4, y: 4 };
}

function copyNinja(n) {
  return { nid: n.nid, duel: n.duel, hp: n.hp, stamina: n.stamina, atk: n.atk, stance: n.stance, seq: n.seq, x: n.x, y: n.y };
}

function createStore() {
  return { duels: 0, ninjas: {}, seq: 1, strikes: 0, dmgSum: 0 };
}

function initDuels(store, count) {
  store.duels = count;
  store.ninjas = {};
  store.seq = 1;
  store.strikes = 0;
  store.dmgSum = 0;
}

function findNinja(store, nid) {
  if (Object.prototype.hasOwnProperty.call(store.ninjas, nid)) {
    return store.ninjas[nid];
  }
  return null;
}

function addNinja(store, ninja) {
  store.ninjas[ninja.nid] = ninja;
  store.seq += 1;
  return ninja;
}

function removeAll(store) {
  store.ninjas = {};
}

function snapshot(store) {
  const snap = {};
  for (const nid of Object.keys(store.ninjas)) {
    snap[nid] = copyNinja(store.ninjas[nid]);
  }
  return { ninjas: snap, seq: store.seq, strikes: store.strikes, dmgSum: store.dmgSum, duels: store.duels };
}

function restore(store, snap) {
  store.ninjas = snap.ninjas;
  store.seq = snap.seq;
  store.strikes = snap.strikes;
  store.dmgSum = snap.dmgSum;
  store.duels = snap.duels;
}

function count(store) {
  return Object.keys(store.ninjas).length;
}

module.exports = {
  MAX_HP, MAX_STAMINA, MAX_ATK, MAX_NINJAS, MAX_DUELS, GRID, HISTORY_DEPTH,
  STANCE_BONUS, STANCE_SCORE, createNinja, copyNinja, createStore, initDuels,
  findNinja, addNinja, removeAll, snapshot, restore, count,
};
