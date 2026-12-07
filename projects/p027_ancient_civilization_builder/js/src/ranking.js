const { structureScore, activeOfKind, visibleItems } = require("./query");

function rankKey(a, b) {
  const delta = structureScore(b) - structureScore(a);
  if (delta !== 0) {
    return delta;
  }
  return a.id - b.id;
}

function topK(state, k) {
  const candidates = visibleItems(state, false);
  candidates.sort(rankKey);
  const picked = candidates.slice(0, k);
  const lines = [];
  for (let i = 0; i < picked.length; i += 1) {
    lines.push(picked[i].id + " " + structureScore(picked[i]));
  }
  lines.push("END " + picked.length);
  return lines;
}

function bestStructure(state) {
  let best = null;
  let bestScore = 0;
  for (let i = 0; i < state.items.length; i += 1) {
    const it = state.items[i];
    if (!it.active) {
      continue;
    }
    const score = structureScore(it);
    if (best === null || score > bestScore) {
      best = it;
      bestScore = score;
    } else if (score === bestScore && it.id < best.id) {
      best = it;
    }
  }
  return [best, bestScore];
}

function topLine(state) {
  const pair = bestStructure(state);
  if (pair[0] === null) {
    return "TOP -1 0";
  }
  return "TOP " + pair[0].id + " " + pair[1];
}

function templeCount(state) {
  return activeOfKind(state, "TEMPLE").length;
}

module.exports = { rankKey, topK, bestStructure, topLine, templeCount };
