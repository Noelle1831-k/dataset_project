"use strict";

const MAX_TILES = 256;

class Store {
  constructor() {
    this.active = false;
    this.width = 0;
    this.height = 0;
    this.background = 0;
    this.tiles = new Map();
  }

  reset(width, height, background) {
    this.active = true;
    this.width = width;
    this.height = height;
    this.background = background;
    this.tiles = new Map();
  }

  hasCanvas() {
    return this.active;
  }

  get(tileId) {
    return this.tiles.get(tileId);
  }

  count() {
    return this.tiles.size;
  }

  allTiles() {
    const identifiers = Array.from(this.tiles.keys());
    identifiers.sort((a, b) => a - b);
    const result = [];
    for (const tileId of identifiers) {
      result.push(copyTile(this.tiles.get(tileId)));
    }
    return result;
  }

  insert(tile) {
    if (this.tiles.has(tile.id) || this.tiles.size >= MAX_TILES) {
      return false;
    }
    this.tiles.set(tile.id, copyTile(tile));
    return true;
  }

  replace(tile) {
    this.tiles.set(tile.id, copyTile(tile));
  }

  erase(tileId) {
    if (!this.tiles.has(tileId)) {
      return false;
    }
    this.tiles.delete(tileId);
    return true;
  }
}

function effectiveSize(tile) {
  let rotatedWidth = tile.w;
  let rotatedHeight = tile.h;
  if (tile.rot % 180 !== 0) {
    rotatedWidth = tile.h;
    rotatedHeight = tile.w;
  }
  return [rotatedWidth + 2 * tile.border, rotatedHeight + 2 * tile.border];
}

function tileArea(tile) {
  const [outerWidth, outerHeight] = effectiveSize(tile);
  return outerWidth * outerHeight;
}

function copyTile(tile) {
  return {
    id: tile.id,
    x: tile.x,
    y: tile.y,
    w: tile.w,
    h: tile.h,
    rot: tile.rot,
    border: tile.border,
  };
}

function footprint(tile) {
  const [outerWidth, outerHeight] = effectiveSize(tile);
  return [tile.x, tile.y, tile.x + outerWidth, tile.y + outerHeight];
}

module.exports = {
  Store,
  MAX_TILES,
  effectiveSize,
  tileArea,
  copyTile,
  footprint,
};
