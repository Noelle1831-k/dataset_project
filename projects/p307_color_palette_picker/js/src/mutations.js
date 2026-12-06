"use strict";

const { formatHex } = require("./parser");
const { Photo } = require("./store");
const { buildPalette } = require("./ranking");

function addPhoto(store, history, pid, colors) {
  if (store.has(pid)) {
    return ["ERR DUP"];
  }
  history.record(store);
  store.insert(new Photo(pid, colors));
  return ["OK PHOTO " + pid + " " + String(colors.length)];
}

function dropPhoto(store, history, pid) {
  if (!store.has(pid)) {
    return ["ERR MISSING"];
  }
  history.record(store);
  store.remove(pid);
  return ["OK DROP " + pid];
}

function extractPalette(store, history, pid, limit) {
  const record = store.get(pid);
  if (record === null) {
    return ["ERR MISSING"];
  }
  if (limit > record.colorCount()) {
    return ["ERR RANGE"];
  }
  history.record(store);
  record.palette = buildPalette(record.colors, limit);
  return ["OK EXTRACT " + pid + " " + String(record.palette.length)];
}

function renderPalette(record) {
  const lines = ["PALETTE " + record.pid + " " + String(record.palette.length)];
  for (const entry of record.palette) {
    lines.push(formatHex([entry[0], entry[1], entry[2]]) + " " + String(entry[3]));
  }
  return lines;
}

function paletteEntries(store, pid) {
  const record = store.get(pid);
  if (record === null) {
    return null;
  }
  return record.palette;
}

module.exports = { addPhoto, dropPhoto, extractPalette, renderPalette, paletteEntries };
