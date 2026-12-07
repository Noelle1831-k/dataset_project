"use strict";

function chamberAt(state, pos) {
  if (pos < 1 || pos > state.n) {
    return -1;
  }
  return pos - 1;
}

function trapDamage(state, pos, defense) {
  const idx = chamberAt(state, pos);
  if (idx < 0) {
    return 0;
  }
  const raw = state.danger[idx] - defense;
  if (raw <= 0) {
    return 0;
  }
  return Math.floor((raw + 1) / 2);
}

function dangerSum(state) {
  let total = 0;
  for (let i = 0; i < state.danger.length; i++) {
    total += state.danger[i];
  }
  return total;
}

function medianDanger(state) {
  if (state.n < 1) {
    return 0;
  }
  const ordered = state.danger.slice().sort((a, b) => a - b);
  return ordered[Math.floor((state.n - 1) / 2)];
}

function rankCandidates(state) {
  const heroes = [];
  for (let i = 0; i < state.heroes.length; i++) {
    heroes.push(state.heroes[i]);
  }
  return heroes;
}

function aliveCount(state) {
  let count = 0;
  for (let i = 0; i < state.heroes.length; i++) {
    if (state.heroes[i].alive) {
      count += 1;
    }
  }
  return count;
}

function topHeroId(state) {
  let best = null;
  for (let i = 0; i < state.heroes.length; i++) {
    const hero = state.heroes[i];
    if (best === null) {
      best = hero;
      continue;
    }
    if (hero.score > best.score) {
      best = hero;
    } else if (hero.score === best.score && hero.id < best.id) {
      best = hero;
    }
  }
  if (best === null) {
    return 0;
  }
  return best.id;
}

module.exports = {
  chamberAt,
  trapDamage,
  dangerSum,
  medianDanger,
  rankCandidates,
  aliveCount,
  topHeroId,
};
