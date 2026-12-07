"use strict";

const parser = require("./parser");
const store = require("./store");

const MAX_TOP = 64;

function rankCompare(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.denied !== b.denied) {
    return b.denied - a.denied;
  }
  if (a.port !== b.port) {
    return a.port - b.port;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function ranked(registry) {
  const items = store.allPorts(registry).slice();
  items.sort(rankCompare);
  return items;
}

function formatRank(position, item) {
  return position + " " + item.id + " " + item.port + " " + item.proto +
    " " + item.action + " " + item.score + " " + item.denied;
}

function topPorts(registry, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const limit = parser.parseInteger(args[0]);
  if (limit === null) {
    return ["ERR INT"];
  }
  if (limit < 0 || limit > MAX_TOP) {
    return ["ERR RANGE"];
  }
  const picked = ranked(registry).slice(0, limit);
  const rows = ["TOP " + picked.length];
  for (let index = 0; index < picked.length; index += 1) {
    rows.push(formatRank(index + 1, picked[index]));
  }
  return rows;
}

module.exports = { MAX_TOP, rankCompare, ranked, formatRank, topPorts };
