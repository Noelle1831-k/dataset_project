"use strict";

const domain = require("./domain");
const { LexError, parseIntToken, parseWord } = require("./lexer");

const FILTER_KEYS = ["owned", "min_def", "sort", "top"];

function parseQuery(args) {
    for (const key of Object.keys(args)) {
    if (!FILTER_KEYS.includes(key)) throw new LexError("ARG");
  }
  const mode = args.owned === undefined ? "any" : parseWord(args.owned);
  if (!["any", "yes", "no"].includes(mode)) throw new LexError("ARG");
  const minDef = args.min_def === undefined ? 0 : parseIntToken(args.min_def);
  if (minDef < 0 || minDef > 10000) throw new LexError("RANGE");
  const sort = args.sort === undefined ? "def" : parseWord(args.sort);
  if (!domain.SORT_KEYS.includes(sort)) throw new LexError("ARG");
  const top = args.top === undefined ? 0 : parseIntToken(args.top);
  if (top < 0 || top > 100) throw new LexError("RANGE");
  return { owned: mode, minDef, sort, top };
}

function selectProvinces(state, query) {
  let rows = domain.WORLD.filter((row) => {
    const owned = state.owned.includes(row[0]);
    if (query.owned === "yes" && !owned) return false;
    if (query.owned === "no" && owned) return false;
    return row[2] >= query.minDef;
  });
  if (query.sort === "id") {
    rows.sort((left, right) => left[0] - right[0]);
  } else {
    const column = { def: 2, income: 3, loot: 4 }[query.sort];
    rows.sort((left, right) => (right[column] - left[column]) || (left[0] - right[0]));
  }
  if (query.top > 0) rows = rows.slice(0, query.top);
  return rows;
}

function renderFilter(state, args) {
  const query = parseQuery(args);
  const rows = selectProvinces(state, query);
  const lines = ["OK FILTER count=" + rows.length];
  rows.forEach((row, index) => {
    const mark = state.owned.includes(row[0]) ? 1 : 0;
    lines.push("T rank=" + (index + 1) + " id=" + row[0] + " name=" + row[1]
      + " def=" + row[2] + " income=" + row[3] + " loot=" + row[4]
      + " owned=" + mark);
  });
  return lines;
}

module.exports = { parseQuery, selectProvinces, renderFilter };
