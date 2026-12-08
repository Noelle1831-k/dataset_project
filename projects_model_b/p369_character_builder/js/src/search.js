"use strict";

const lex = require("./lexer");
const metrics = require("./metrics");
const { idCompare } = require("./registry");

function optionalEnum(args, key, choices) {
  if (!(key in args)) return null;
  try {
    return lex.decodeEnum(args[key], choices);
  } catch (error) {
    throw new lex.LexError("BAD_ARG");
  }
}

function optionalInt(args, key, low, high) {
  if (!(key in args)) return null;
  try {
    return lex.decodeInt(args[key], low, high);
  } catch (error) {
    throw new lex.LexError("BAD_ARG");
  }
}

function createQuery(args) {
  const query = {
    race: optionalEnum(args, "race", ["HUMAN", "ELF", "DWARF", "ORC"]),
    klass: optionalEnum(args, "class", ["WARRIOR", "MAGE", "ROGUE", "CLERIC"]),
    minLevel: optionalInt(args, "min_level", 0, 99),
    maxLevel: optionalInt(args, "max_level", 0, 99),
    sort: optionalEnum(args, "sort", ["SCORE", "NAME", "LEVEL", "XP", "POINTS"]) ?? "SCORE",
    order: optionalEnum(args, "order", ["ASC", "DESC"]) ?? "DESC",
    top: optionalInt(args, "top", 1, 1000),
  };
  const allowed = new Set(["race", "class", "min_level", "max_level", "sort", "order", "top"]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) throw new lex.LexError("BAD_ARG");
  }
  return query;
}

function matches(character, query) {
  if (query.race !== null && character.race !== query.race) return false;
  if (query.klass !== null && character.klass !== query.klass) return false;
  if (query.minLevel !== null && character.level < query.minLevel) return false;
  if (query.maxLevel !== null && character.level > query.maxLevel) return false;
  return true;
}

function selectRows(characters, query) {
  const rows = characters.filter((item) => matches(item, query));
  const keyOf = {
    SCORE: (item) => metrics.scoreValue(item),
    NAME: (item) => item.name,
    LEVEL: (item) => item.level,
    XP: (item) => item.xp,
    POINTS: (item) => item.points,
  }[query.sort];
  const descending = query.order === "DESC";
  rows.sort((left, right) => {
    const a = keyOf(left);
    const b = keyOf(right);
    let compared = 0;
    if (a < b) compared = -1;
    else if (a > b) compared = 1;
    if (compared !== 0) return descending ? -compared : compared;
    return idCompare(left.id, right.id);
  });
  return query.top === null ? rows : rows.slice(0, query.top);
}

function renderReport(characters, args) {
  const query = createQuery(args);
  const rows = selectRows(characters, query);
  const scores = rows.map((row) => metrics.scoreValue(row));
  const lines = [`OK REPORT count=${rows.length} ${metrics.summaryLine(scores)}`];
  rows.forEach((row, index) => lines.push(metrics.rankLine(index + 1, row)));
  return lines;
}

module.exports = { createQuery, matches, selectRows, renderReport };
