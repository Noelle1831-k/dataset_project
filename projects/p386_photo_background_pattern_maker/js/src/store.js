"use strict";

const MAX_LAYERS = 32;
const MAX_ELEMS = 128;
const MAX_HISTORY = 64;

class Layer {
  constructor(lid, style, color, size, opacity, repeat) {
    this.id = lid;
    this.style = style;
    this.color = color;
    this.size = size;
    this.opacity = opacity;
    this.repeat = repeat;
  }
}

class Elem {
  constructor(eid, lid, x, y, w, h) {
    this.id = eid;
    this.layer = lid;
    this.x = x;
    this.y = y;
    this.w = w;
    this.h = h;
  }
}

class App {
  constructor() {
    this.w = 0;
    this.h = 0;
    this.active = false;
    this.layers = [];
    this.elems = [];
    this.history = [];
  }

  reset(w, h) {
    this.w = w;
    this.h = h;
    this.active = true;
    this.layers = [];
    this.elems = [];
    this.history = [];
  }

  findLayer(lid) {
    return this.layers.findIndex((layer) => layer.id === lid);
  }

  findElem(eid) {
    return this.elems.findIndex((elem) => elem.id === eid);
  }

  insertLayer(pos, layer) {
    const at = pos < 0 || pos > this.layers.length ? this.layers.length : pos;
    this.layers.splice(at, 0, layer);
  }

  insertElem(pos, elem) {
    const at = pos < 0 || pos > this.elems.length ? this.elems.length : pos;
    this.elems.splice(at, 0, elem);
  }

  addLayer(layer) {
    if (this.layers.length >= MAX_LAYERS) {
      return false;
    }
    this.layers.push(layer);
    return true;
  }

  addElem(elem) {
    if (this.elems.length >= MAX_ELEMS) {
      return false;
    }
    this.elems.push(elem);
    return true;
  }

  removeElem(eid) {
    const idx = this.findElem(eid);
    if (idx < 0) {
      return false;
    }
    this.elems.splice(idx, 1);
    return true;
  }

  removeLayer(lid) {
    const idx = this.findLayer(lid);
    if (idx < 0) {
      return -1;
    }
    let removed = 0;
    const keep = [];
    for (const elem of this.elems) {
      if (elem.layer === lid) {
        removed += 1;
      } else {
        keep.push(elem);
      }
    }
    this.elems = keep;
    this.layers.splice(idx, 1);
    return removed;
  }
}

function newApp() {
  return new App();
}

module.exports = { MAX_LAYERS, MAX_ELEMS, MAX_HISTORY, Layer, Elem, App, newApp };
