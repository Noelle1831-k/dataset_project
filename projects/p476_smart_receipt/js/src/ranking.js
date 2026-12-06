"use strict";
// Deterministic multi-key ranking and top-K selection.
const { parseIntStrict, parseCategory, parseDate } = require("./parser");
const { scan, project, compareRanked } = require("./query");
const RANK_LIMIT = 100;

function orderByRank(items) {
  const ordered = items.slice();
  ordered.sort(compareRanked);
  return ordered;
}

function selectTop(store, k, category, dateLo, dateHi) {
  const found = scan(store, category, dateLo, dateHi, 0, 100000000);
  const ordered = orderByRank(found);
  if (ordered.length > k) {
    return ordered.slice(0, k);
  }
  return ordered;
}

function handleTop(store, args) {
  if (args.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const k = parseIntStrict(args[0], 1, RANK_LIMIT);
  if (k === null) {
    return ["ERR LIMIT"];
  }
  const category = parseCategory(args[1], true);
  if (category === null) {
    return ["ERR NAME"];
  }
  const dateLo = parseDate(args[2]);
  if (dateLo === null) {
    return ["ERR DATE"];
  }
  const dateHi = parseDate(args[3]);
  if (dateHi === null) {
    return ["ERR DATE"];
  }
  if (dateLo > dateHi) {
    return ["ERR RANGE"];
  }
  const chosen = selectTop(store, k, category, dateLo, dateHi);
  const lines = ["TOP " + chosen.length];
  for (let i = 0; i < chosen.length; i += 1) {
    lines.push(project(chosen[i]));
  }
  return lines;
}

module.exports = { orderByRank, selectTop, handleTop, RANK_LIMIT };
