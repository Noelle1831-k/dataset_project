"use strict";

function footprint(asset, deco) {
  return [asset.w * deco.scale, asset.h * deco.scale];
}

function area(asset, deco) {
  const sides = footprint(asset, deco);
  return sides[0] * sides[1];
}

function intersects(asset, deco, x1, y1, x2, y2) {
  const sides = footprint(asset, deco);
  const right = deco.x + sides[0] - 1;
  const bottom = deco.y + sides[1] - 1;
  return deco.x <= x2 && right >= x1 && deco.y <= y2 && bottom >= y1;
}

class Store {
  constructor() {
    this.assets = new Map();
    this.decos = new Map();
  }

  snapshot() {
    const assets = new Map();
    const decos = new Map();
    for (const [key, value] of this.assets) {
      assets.set(key, { ...value });
    }
    for (const [key, value] of this.decos) {
      decos.set(key, { ...value });
    }
    return [assets, decos];
  }

  restore(snap) {
    this.assets = new Map();
    this.decos = new Map();
    for (const [key, value] of snap[0]) {
      this.assets.set(key, { ...value });
    }
    for (const [key, value] of snap[1]) {
      this.decos.set(key, { ...value });
    }
  }

  addAsset(ident, kind, width, height, color) {
    this.assets.set(ident, { kind: kind, w: width, h: height, color: color });
    return width * height;
  }

  addDeco(ident, assetId, x, y, scale) {
    const record = { asset: assetId, x: x, y: y, scale: scale };
    this.decos.set(ident, record);
    return area(this.assets.get(assetId), record);
  }

  moveDeco(ident, x, y) {
    const record = this.decos.get(ident);
    record.x = x;
    record.y = y;
  }

  scaleDeco(ident, scale) {
    const record = this.decos.get(ident);
    record.scale = scale;
    return area(this.assets.get(record.asset), record);
  }

  deleteDeco(ident) {
    this.decos.delete(ident);
  }

  decoIds() {
    return Array.from(this.decos.keys()).sort();
  }

  record(ident) {
    const deco = this.decos.get(ident);
    const asset = this.assets.get(deco.asset);
    const sides = footprint(asset, deco);
    return [ident, deco.asset, asset.kind, asset.color, deco.x, deco.y, deco.scale, sides[0] * sides[1]];
  }

  allRecords() {
    return this.decoIds().map((ident) => this.record(ident));
  }
}

module.exports = { Store, footprint, area, intersects };
