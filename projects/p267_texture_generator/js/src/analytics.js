"use strict";

const { checksum } = require("./store");

function err(code) {
  return "ERR " + code;
}

function okLine(head, parts) {
  let text = "OK " + head;
  for (const part of parts) {
    text += " " + String(part);
  }
  return text;
}

function globalStats(store) {
  const layers = store.count();
  let pixels = 0;
  let total = 0;
  let acc = 0;
  for (const id of store.ids()) {
    const layer = store.get(id);
    pixels += layer.pixels.length;
    for (const value of layer.pixels) {
      total += value;
    }
    acc = (acc * 131 + checksum(layer)) % 1000003;
  }
  const mean = pixels > 0 ? Math.floor(total / pixels) : 0;
  return [layers, pixels, total, mean, acc];
}

function globalLine(store) {
  return okLine("STATS ALL", globalStats(store));
}

module.exports = { err, okLine, globalStats, globalLine };
