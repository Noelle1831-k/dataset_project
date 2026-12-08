// Colour range predicate filtering and deterministic top-K ranking.
function boundsCenter(bounds) {
  return [
    Math.floor((bounds[0] + bounds[3]) / 2),
    Math.floor((bounds[1] + bounds[4]) / 2),
    Math.floor((bounds[2] + bounds[5]) / 2),
  ];
}

function tileDistance(tile, center) {
  return Math.abs(tile.r - center[0]) +
    Math.abs(tile.g - center[1]) +
    Math.abs(tile.b - center[2]);
}

function inWindow(tile, bounds) {
  return tile.r >= bounds[0] && tile.r <= bounds[3] &&
    tile.g >= bounds[1] && tile.g <= bounds[4] &&
    tile.b >= bounds[2] && tile.b <= bounds[5];
}

function compareHits(left, right) {
  if (left.dist !== right.dist) {
    return left.dist - right.dist;
  }
  if (left.tid < right.tid) {
    return -1;
  }
  if (left.tid > right.tid) {
    return 1;
  }
  return 0;
}

function filterTiles(registry, bounds, top) {
  const center = boundsCenter(bounds);
  const hits = [];
  registry.tileIds().forEach((tid) => {
    const tile = registry.tile(tid);
    if (!inWindow(tile, bounds)) {
      return;
    }
    hits.push({ dist: tileDistance(tile, center), tid, stock: tile.stock });
  });
  hits.sort(compareHits);
  return hits.slice(0, top);
}

function scanCells(mosaic, predicate) {
  const found = [];
  for (let index = 0; index < mosaic.cells.length; index += 1) {
    const tid = mosaic.cells[index];
    if (tid === null) {
      continue;
    }
    if (predicate(tid)) {
      found.push({ index, tid });
    }
  }
  return found;
}

module.exports = {
  boundsCenter, tileDistance, inWindow, compareHits,
  filterTiles, scanCells,
};
