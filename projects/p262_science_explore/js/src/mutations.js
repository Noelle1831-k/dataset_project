"use strict";

const parser = require("./parser");
const history = require("./history");
const { Item } = require("./store");

function add(store, args) {
  if (args.length !== 4) {
    return ["ERR ARG"];
  }
  const [ident, fieldText, costText, qualityText] = args;
  if (!parser.validId(ident)) {
    return ["ERR ARG"];
  }
  const field = parser.fieldIndex(fieldText);
  if (field < 0) {
    return ["ERR FIELD"];
  }
  const cost = parser.parseBounded(costText, 0, 100000);
  const quality = parser.parseBounded(qualityText, 0, 100);
  if (cost === null || quality === null) {
    return ["ERR RANGE"];
  }
  if (store.get(ident) !== undefined) {
    return ["ERR EXISTS"];
  }
  history.record(store, "ADD", ident);
  store.add(new Item(ident, field, cost, quality));
  return ["OK ADD " + ident];
}

function update(store, args) {
  if (args.length !== 3) {
    return ["ERR ARG"];
  }
  const [ident, costText, qualityText] = args;
  if (!parser.validId(ident)) {
    return ["ERR ARG"];
  }
  const cost = parser.parseBounded(costText, 0, 100000);
  const quality = parser.parseBounded(qualityText, 0, 100);
  if (cost === null || quality === null) {
    return ["ERR RANGE"];
  }
  const item = store.get(ident);
  if (item === undefined) {
    return ["ERR NOTFOUND"];
  }
  history.record(store, "SET", ident, item.cost, item.quality);
  item.cost = cost;
  item.quality = quality;
  return ["OK SET " + ident];
}

function remove(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const ident = args[0];
  if (!parser.validId(ident)) {
    return ["ERR ARG"];
  }
  const item = store.get(ident);
  if (item === undefined) {
    return ["ERR NOTFOUND"];
  }
  history.record(store, "DEL", ident, item.cost, item.quality,
    item.runs, item.last, item.field);
  store.remove(ident);
  return ["OK DEL " + ident];
}

function run(store, args) {
  if (args.length !== 2) {
    return ["ERR ARG"];
  }
  const [ident, sampleText] = args;
  if (!parser.validId(ident)) {
    return ["ERR ARG"];
  }
  const samples = parser.parseBounded(sampleText, 1, 1000);
  if (samples === null) {
    return ["ERR RANGE"];
  }
  const item = store.get(ident);
  if (item === undefined) {
    return ["ERR NOTFOUND"];
  }
  history.record(store, "RUN", ident, item.cost, item.quality, item.runs, item.last);
  const value = Math.floor((item.quality * 1000) / (item.cost + 10)) + samples;
  item.runs += 1;
  item.last = value;
  return ["RESULT " + ident + " " + value];
}

module.exports = { add, update, remove, run };
