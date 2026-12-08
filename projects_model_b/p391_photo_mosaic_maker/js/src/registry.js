// Indexed repositories for source tiles and mosaic canvases.
const { makeTile, makeMosaic } = require("./domain");

function createRegistry() {
  const tiles = new Map();
  const mosaics = new Map();

  function putTile(tid, r, g, b, stock) {
    const existing = tiles.get(tid);
    if (existing === undefined) {
      tiles.set(tid, makeTile(tid, r, g, b, stock));
      return tiles.get(tid);
    }
    existing.r = r;
    existing.g = g;
    existing.b = b;
    existing.stock = stock;
    return existing;
  }

  function tile(tid) {
    return tiles.get(tid);
  }

  function mosaic(mid) {
    return mosaics.get(mid);
  }

  function addMosaic(mid, cols, rows, mode) {
    const created = makeMosaic(mid, cols, rows, mode);
    mosaics.set(mid, created);
    return created;
  }

  function tileIds() {
    return Array.from(tiles.keys()).sort();
  }

  function mosaicIds() {
    return Array.from(mosaics.keys()).sort();
  }

  function totalTiles() {
    return tiles.size;
  }

  function totalStock() {
    let total = 0;
    tiles.forEach((tileEntry) => {
      total += tileEntry.stock;
    });
    return total;
  }

  function filledCount(target) {
    let filled = 0;
    for (let i = 0; i < target.cells.length; i += 1) {
      if (target.cells[i] !== null) {
        filled += 1;
      }
    }
    return filled;
  }

  function freeCells(target) {
    return target.cells.length - filledCount(target);
  }

  return {
    tiles, mosaics, putTile, tile, mosaic, addMosaic,
    tileIds, mosaicIds, totalTiles, totalStock, filledCount, freeCells,
  };
}

module.exports = { createRegistry };
