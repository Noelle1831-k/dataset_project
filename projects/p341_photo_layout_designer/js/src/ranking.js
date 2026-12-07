// Deterministic multi-key ranking and top-K selection.

function scoreOf(tile) {
  const area = tile.w * tile.h;
  return Math.floor((area * (tile.tone + 1)) / 256);
}

function rankKey(tile) {
  return [-(tile.w * tile.h), -tile.tone, tile.tid];
}

function compareRank(a, b) {
  if (a[0] !== b[0]) {
    return a[0] - b[0];
  }
  if (a[1] !== b[1]) {
    return a[1] - b[1];
  }
  if (a[2] < b[2]) {
    return -1;
  }
  if (a[2] > b[2]) {
    return 1;
  }
  return 0;
}

function ranked(state) {
  const tiles = state.allTiles();
  tiles.sort((a, b) => compareRank(rankKey(a), rankKey(b)));
  return tiles;
}

function topK(state, k) {
  const ordered = ranked(state);
  if (k <= 0) {
    return [];
  }
  if (k >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, k);
}

function renderRank(state, k) {
  const chosen = topK(state, k);
  const lines = ["RANK " + chosen.length];
  for (let i = 0; i < chosen.length; i += 1) {
    const tile = chosen[i];
    lines.push((i + 1) + " " + tile.tid + " " + (tile.w * tile.h) + " " + scoreOf(tile));
  }
  return lines;
}

function bestByTone(state) {
  const tiles = state.allTiles();
  let best = null;
  for (let i = 0; i < tiles.length; i += 1) {
    const tile = tiles[i];
    if (best === null) {
      best = tile;
      continue;
    }
    if (tile.tone > best.tone) {
      best = tile;
    } else if (tile.tone === best.tone && tile.tid < best.tid) {
      best = tile;
    }
  }
  return best;
}

module.exports = { scoreOf, rankKey, compareRank, ranked, topK, renderRank, bestByTone };
