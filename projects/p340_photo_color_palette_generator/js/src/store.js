"use strict";

const UNSET = -1;
const MAX_DIM = 256;
const MAX_PIXELS = 65536;

class Image {
  constructor(ident, width, height) {
    this.ident = ident;
    this.width = width;
    this.height = height;
    this.cells = new Array(width * height).fill(UNSET);
  }
}

class Store {
  constructor() {
    this.images = Object.create(null);
    this.created = [];
    this.history = [];
  }
}

function newStore() {
  return new Store();
}

function findImage(store, ident) {
  if (ident === null || ident === undefined) {
    return null;
  }
  if (!(ident in store.images)) {
    return null;
  }
  return store.images[ident];
}

function hasImage(store, ident) {
  if (ident === null || ident === undefined) {
    return false;
  }
  return ident in store.images;
}

function createImage(store, ident, width, height) {
  const image = new Image(ident, width, height);
  store.images[ident] = image;
  store.created.push(ident);
  return image;
}

function dropImage(store, ident) {
  if (ident in store.images) {
    delete store.images[ident];
  }
  const pos = store.created.indexOf(ident);
  if (pos >= 0) {
    store.created.splice(pos, 1);
  }
}

function cellIndex(image, x, y) {
  return y * image.width + x;
}

function inBounds(image, x, y) {
  if (x < 0 || x >= image.width) {
    return false;
  }
  if (y < 0 || y >= image.height) {
    return false;
  }
  return true;
}

function filledCount(image) {
  let total = 0;
  for (let i = 0; i < image.cells.length; i += 1) {
    if (image.cells[i] !== UNSET) {
      total += 1;
    }
  }
  return total;
}

function rectCells(image, x0, y0, x1, y1) {
  const indices = [];
  let y = y0;
  while (y <= y1) {
    const base = y * image.width;
    let x = x0;
    while (x <= x1) {
      indices.push(base + x);
      x += 1;
    }
    y += 1;
  }
  return indices;
}

function validRect(image, x0, y0, x1, y1) {
  if (!inBounds(image, x0, y0)) {
    return false;
  }
  if (!inBounds(image, x1, y1)) {
    return false;
  }
  if (x0 > x1 || y0 > y1) {
    return false;
  }
  return true;
}

module.exports = {
  UNSET,
  MAX_DIM,
  MAX_PIXELS,
  Image,
  Store,
  newStore,
  findImage,
  hasImage,
  createImage,
  dropImage,
  cellIndex,
  inBounds,
  filledCount,
  rectCells,
  validRect,
};
