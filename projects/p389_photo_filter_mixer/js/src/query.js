"use strict";

const history = require("./history");

function totalPixels(store) {
  let total = 0;
  for (let i = 0; i < store.imageOrder.length; i += 1) {
    const img = store.findImage(store.imageOrder[i]);
    if (img !== null) {
      total += img.n;
    }
  }
  return total;
}

function listImages(store) {
  const rows = [];
  for (let i = 0; i < store.imageOrder.length; i += 1) {
    const img = store.findImage(store.imageOrder[i]);
    if (img === null) {
      continue;
    }
    rows.push("IMG " + img.id + " " + img.w + " " + img.h + " " + history.summary(img));
  }
  return rows;
}

function listFilters(store) {
  const rows = [];
  for (let i = 0; i < store.filterOrder.length; i += 1) {
    const filt = store.findFilter(store.filterOrder[i]);
    if (filt === null) {
      continue;
    }
    rows.push("FIL " + filt.id + " " + filt.op);
  }
  return rows;
}

function cmdList(store) {
  const head = "LIST images=" + store.imageOrder.length +
    " filters=" + store.filterOrder.length +
    " pixels=" + totalPixels(store);
  const lines = [head];
  for (const row of listImages(store)) {
    lines.push(row);
  }
  for (const row of listFilters(store)) {
    lines.push(row);
  }
  return lines;
}

module.exports = { totalPixels, listImages, listFilters, cmdList };
