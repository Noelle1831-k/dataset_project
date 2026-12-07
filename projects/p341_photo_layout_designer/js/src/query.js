// Listing, point hit-testing and range scans over the tile store.

function compareKeys(a, b) {
  if (a.z !== b.z) {
    return a.z - b.z;
  }
  if (a.tid < b.tid) {
    return -1;
  }
  if (a.tid > b.tid) {
    return 1;
  }
  return 0;
}

function sortedTiles(state) {
  const tiles = state.allTiles();
  tiles.sort(compareKeys);
  return tiles;
}

function formatTile(tile) {
  return "TILE " + tile.tid + " " + tile.x + " " + tile.y + " " + tile.w + " " +
    tile.h + " " + tile.z + " " + tile.border + " " + tile.tone;
}

function listTiles(state) {
  const lines = ["LIST " + state.count()];
  const tiles = sortedTiles(state);
  for (let i = 0; i < tiles.length; i += 1) {
    lines.push(formatTile(tiles[i]));
  }
  return lines;
}

function containsPoint(tile, px, py) {
  if (px < tile.x || py < tile.y) {
    return false;
  }
  if (px >= tile.x + tile.w || py >= tile.y + tile.h) {
    return false;
  }
  return true;
}

function queryPoint(state, px, py) {
  const hits = [];
  const tiles = state.allTiles();
  for (let i = 0; i < tiles.length; i += 1) {
    if (containsPoint(tiles[i], px, py)) {
      hits.push(tiles[i]);
    }
  }
  hits.sort((a, b) => {
    if (a.z !== b.z) {
      return b.z - a.z;
    }
    if (a.tid < b.tid) {
      return -1;
    }
    return a.tid > b.tid ? 1 : 0;
  });
  const parts = ["HIT", String(hits.length)];
  for (let i = 0; i < hits.length; i += 1) {
    parts.push(hits[i].tid);
  }
  return parts.join(" ");
}

function queryRect(state, x0, y0, x1, y1) {
  const out = [];
  const tiles = state.allTiles();
  for (let i = 0; i < tiles.length; i += 1) {
    const tile = tiles[i];
    if (tile.x >= x0 && tile.x <= x1 && tile.y >= y0 && tile.y <= y1) {
      out.push(tile);
    }
  }
  out.sort(compareKeys);
  return out;
}

function findByPrefix(state, prefix) {
  const out = [];
  const tiles = sortedTiles(state);
  for (let i = 0; i < tiles.length; i += 1) {
    if (tiles[i].tid.indexOf(prefix) === 0) {
      out.push(tiles[i]);
    }
  }
  return out;
}

module.exports = { compareKeys, sortedTiles, formatTile, listTiles, containsPoint, queryPoint, queryRect, findByPrefix };
