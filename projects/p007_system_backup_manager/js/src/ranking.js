"use strict";

const parser = require("./parser");

function volumeSortKey(vol) {
  const id = parser.numericId(vol.vid, "V");
  if (id === null) {
    return -1;
  }
  return id;
}

function sortedVolumes(vault) {
  const vols = Array.from(vault.volumes.values());
  vols.sort((left, right) => volumeSortKey(left) - volumeSortKey(right));
  return vols;
}

function rankBest(vols) {
  let best = null;
  let bestValue = null;
  for (let i = 0; i < vols.length; i += 1) {
    const vol = vols[i];
    const value = vol.savings();
    if (best === null) {
      best = vol;
      bestValue = value;
      continue;
    }
    if (value > bestValue) {
      best = vol;
      bestValue = value;
    } else if (value === bestValue && volumeSortKey(vol) < volumeSortKey(best)) {
      best = vol;
    }
  }
  return best;
}

function selectRecent(vol, limit) {
  const chosen = [];
  let cap = limit;
  if (cap > parser.MAX_LIMIT) {
    cap = parser.MAX_LIMIT;
  }
  if (cap < parser.MIN_LIMIT) {
    return chosen;
  }
  let index = vol.snaps.length - 1;
  while (index >= 0 && chosen.length < cap) {
    chosen.push(vol.snaps[index]);
    index -= 1;
  }
  return chosen;
}

module.exports = { volumeSortKey, sortedVolumes, rankBest, selectRecent };
