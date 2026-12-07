"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const storeMod = require("./store");

function itemRow(item) {
  return [
    item.id, item.layer, item.x, item.y, item.w, item.h,
    item.color, item.brush, item.size, item.opacity, item.blend,
  ].join(" ");
}

function queryList(store, args) {
  if (args.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const [layer, layerErr] = parser.parseFilterLayer(args[0]);
  if (layerErr !== null) {
    return [layerErr];
  }
  const [blend, blendErr] = parser.parseFilterBlend(args[1]);
  if (blendErr !== null) {
    return [blendErr];
  }
  const [low, lowErr] = parser.intIn(args[2], 0, 100);
  if (lowErr !== null) {
    return [lowErr];
  }
  const [high, highErr] = parser.intIn(args[3], 0, 100);
  if (highErr !== null) {
    return [highErr];
  }
  if (low > high) {
    return ["ERR RANGE"];
  }
  const rows = [];
  const items = storeMod.allItems(store);
  for (let i = 0; i < items.length; i += 1) {
    const item = items[i];
    if (layer >= 0 && item.layer !== layer) {
      continue;
    }
    if (blend !== "ALL" && item.blend !== blend) {
      continue;
    }
    if (item.opacity < low || item.opacity > high) {
      continue;
    }
    rows.push(itemRow(item));
  }
  return [String(rows.length)].concat(rows);
}

function queryTop(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const metric = args[0];
  if (["area", "weight", "opacity", "size"].indexOf(metric) < 0) {
    return ["ERR VALUE"];
  }
  const [k, kErr] = parser.intIn(args[1], 1, 100);
  if (kErr !== null) {
    return [kErr];
  }
  const [layer, layerErr] = parser.parseFilterLayer(args[2]);
  if (layerErr !== null) {
    return [layerErr];
  }
  const values = ranking.topItems(store, metric, k, layer);
  const rows = [String(values.length)];
  for (let i = 0; i < values.length; i += 1) {
    rows.push(String(i + 1) + " " + values[i][1] + " " + String(values[i][0]));
  }
  return rows;
}

function handleQuery(store, args) {
  if (args.length === 0) {
    return ["ERR SYNTAX"];
  }
  if (args[0] === "LIST") {
    return queryList(store, args.slice(1));
  }
  if (args[0] === "TOP") {
    return queryTop(store, args.slice(1));
  }
  return ["ERR SYNTAX"];
}

module.exports = { itemRow, queryList, queryTop, handleQuery };
