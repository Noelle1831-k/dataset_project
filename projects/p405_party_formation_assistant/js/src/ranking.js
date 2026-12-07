"use strict";

const { evaluateParty } = require("./analytics");

const MAX_PASSES = 4;

function topK(roster, k) {
  if (k <= 0) {
    return [];
  }
  const ordered = roster.slice().sort((a, b) => {
    if (b.power !== a.power) {
      return b.power - a.power;
    }
    if (b.synergy !== a.synergy) {
      return b.synergy - a.synergy;
    }
    return a.id - b.id;
  });
  return ordered.slice(0, Math.min(k, ordered.length));
}

function scoreOf(roster, ids) {
  return evaluateParty(roster, ids)[0];
}

function greedyPicks(roster, maxsize) {
  const pool = roster.slice().sort((a, b) => a.id - b.id);
  const selected = [];
  while (selected.length < maxsize) {
    let best = null;
    let bestKey = null;
    for (let i = 0; i < pool.length; i += 1) {
      const ch = pool[i];
      if (selected.indexOf(ch.id) >= 0) {
        continue;
      }
      const trial = selected.concat([ch.id]);
      const score = scoreOf(roster, trial);
      const better = bestKey === null ||
        score > bestKey.score ||
        (score === bestKey.score && ch.power > bestKey.power) ||
        (score === bestKey.score && ch.power === bestKey.power && ch.id < bestKey.id);
      if (better) {
        bestKey = { score, power: ch.power, id: ch.id };
        best = ch;
      }
    }
    if (best === null) {
      break;
    }
    selected.push(best.id);
  }
  return selected;
}

function improve(roster, selected, maxsize) {
  const pool = roster.slice().sort((a, b) => a.id - b.id);
  let picks = selected.slice();
  let passes = 0;
  let improved = true;
  while (improved && passes < MAX_PASSES) {
    improved = false;
    passes += 1;
    const slots = picks.slice().sort((a, b) => a - b);
    for (let s = 0; s < slots.length; s += 1) {
      const slot = slots[s];
      const baseIds = picks.filter((cid) => cid !== slot);
      let bestId = null;
      let bestScore = scoreOf(roster, baseIds);
      for (let i = 0; i < pool.length; i += 1) {
        const ch = pool[i];
        if (baseIds.indexOf(ch.id) >= 0) {
          continue;
        }
        const trial = baseIds.concat([ch.id]);
        const score = scoreOf(roster, trial);
        if (score > bestScore) {
          bestScore = score;
          bestId = ch.id;
        }
      }
      if (bestId !== null) {
        picks = baseIds.concat([bestId]);
        improved = true;
      }
    }
  }
  return picks;
}

function buildParty(roster, maxsize) {
  if (roster.length === 0 || maxsize <= 0) {
    return { score: 0, ids: [] };
  }
  let selected = greedyPicks(roster, maxsize);
  selected = improve(roster, selected, maxsize);
  selected.sort((a, b) => a - b);
  return { score: scoreOf(roster, selected), ids: selected };
}

module.exports = { topK, buildParty };
