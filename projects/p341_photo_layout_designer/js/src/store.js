// Tile store: entity container, id map and canvas state.

const DEFAULT_W = 1200;
const DEFAULT_H = 800;

class Tile {
  constructor(tid, x, y, w, h, z, border, tone) {
    this.tid = tid;
    this.x = x;
    this.y = y;
    this.w = w;
    this.h = h;
    this.z = z;
    this.border = border;
    this.tone = tone;
  }

  clone() {
    return new Tile(this.tid, this.x, this.y, this.w, this.h,
      this.z, this.border, this.tone);
  }

  area() {
    return this.w * this.h;
  }

  outerArea() {
    return (this.w + 2 * this.border) * (this.h + 2 * this.border);
  }
}

class Store {
  constructor() {
    this.cw = DEFAULT_W;
    this.ch = DEFAULT_H;
    this.tiles = {};
    this.order = [];
  }

  reset() {
    this.tiles = {};
    this.order = [];
  }

  count() {
    return this.order.length;
  }

  has(tid) {
    return Object.prototype.hasOwnProperty.call(this.tiles, tid);
  }

  get(tid) {
    if (!this.has(tid)) {
      return null;
    }
    return this.tiles[tid];
  }

  addTile(tile) {
    this.tiles[tile.tid] = tile;
    this.order.push(tile.tid);
  }

  dropTile(tid) {
    if (this.has(tid)) {
      delete this.tiles[tid];
    }
    const keep = [];
    for (let i = 0; i < this.order.length; i += 1) {
      if (this.order[i] !== tid) {
        keep.push(this.order[i]);
      }
    }
    this.order = keep;
  }

  ids() {
    return this.order.slice();
  }

  allTiles() {
    const out = [];
    for (let i = 0; i < this.order.length; i += 1) {
      const tile = this.get(this.order[i]);
      if (tile !== null) {
        out.push(tile);
      }
    }
    return out;
  }

  rebuild(tiles) {
    this.tiles = {};
    this.order = [];
    for (let i = 0; i < tiles.length; i += 1) {
      this.addTile(tiles[i]);
    }
  }
}

module.exports = { DEFAULT_W, DEFAULT_H, Tile, Store };
