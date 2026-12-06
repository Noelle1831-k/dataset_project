"use strict";

const MAX_HISTORY = 64;
const MAX_OBJECTS = 512;

function newObject(oid, name, kind, ra, dec, mag, constellation) {
  return { id: oid, name, kind, ra, dec, mag, const: constellation };
}

function copyObject(obj) {
  if (obj === undefined || obj === null) {
    return null;
  }
  return {
    id: obj.id,
    name: obj.name,
    kind: obj.kind,
    ra: obj.ra,
    dec: obj.dec,
    mag: obj.mag,
    const: obj.const,
  };
}

function idiv(num, den) {
  if (den === 0) {
    return 0;
  }
  const neg = (num < 0) !== (den < 0);
  const q = Math.floor(Math.abs(num) / Math.abs(den));
  return neg ? -q : q;
}

function normalizeDeg(value, span) {
  let r = value % span;
  if (r < 0) {
    r += span;
  }
  return r;
}

class Catalog {
  constructor() {
    this.items = new Map();
    this.order = [];
  }

  count() {
    return this.order.length;
  }

  full() {
    return this.order.length >= MAX_OBJECTS;
  }

  find(oid) {
    const obj = this.items.get(oid);
    return obj === undefined ? null : obj;
  }

  insert(obj) {
    if (this.items.has(obj.id)) {
      return false;
    }
    if (this.full()) {
      return false;
    }
    this.items.set(obj.id, obj);
    this.order.push(obj.id);
    return true;
  }

  remove(oid) {
    if (!this.items.has(oid)) {
      return null;
    }
    const gone = this.items.get(oid);
    this.items.delete(oid);
    let idx = 0;
    while (idx < this.order.length) {
      if (this.order[idx] === oid) {
        this.order.splice(idx, 1);
        break;
      }
      idx += 1;
    }
    return gone;
  }

  ids() {
    const out = this.order.slice();
    out.sort((a, b) => a - b);
    return out;
  }
}

class Observer {
  constructor() {
    this.lat = 0;
    this.lon = 0;
    this.utc = 0;
    this.active = false;
  }

  configure(lat, lon, utc) {
    this.lat = lat;
    this.lon = lon;
    this.utc = utc;
    this.active = true;
  }

  lstMdeg() {
    return normalizeDeg(this.utc * 250 + this.lon, 360000);
  }
}

module.exports = { MAX_HISTORY, MAX_OBJECTS, newObject, copyObject, idiv, normalizeDeg, Catalog, Observer };
