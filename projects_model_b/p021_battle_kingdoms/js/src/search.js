"use strict";

const { ArgError, decodeInt, parseChoice, requireArgs } = require("./lexer");
const { power, totalTroops } = require("./domain");

const FILTER_KEYS = ["POWER", "GOLD", "WOOD", "STONE", "TROOPS", "WALLS", "RAIDS"];
const FILTER_OPS = ["LT", "LE", "EQ", "GE", "GT"];
const MAX_RANK = 50;

function metricValue(kingdom, key) {
  if (key === "POWER") return power(kingdom);
  if (key === "TROOPS") return totalTroops(kingdom);
  if (key === "WALLS") return kingdom.walls;
  if (key === "RAIDS") return kingdom.raidsWon;
  return kingdom[key.toLowerCase()];
}

function matches(value, op, target) {
  if (op === "LT") return value < target;
  if (op === "LE") return value <= target;
  if (op === "EQ") return value === target;
  if (op === "GE") return value >= target;
  return value > target;
}

function select(kingdoms, key, op, target) {
  const rows = [];
  for (const kingdom of kingdoms) {
    const value = metricValue(kingdom, key);
    if (matches(value, op, target)) rows.push({ kingdom, value });
  }
  rows.sort((left, right) => right.value - left.value || left.kingdom.name.localeCompare(right.kingdom.name));
  return rows;
}

function parseFilter(tokens) {
  requireArgs(tokens, 3);
  return {
    key: parseChoice(tokens[0], FILTER_KEYS, "KEY"),
    op: parseChoice(tokens[1], FILTER_OPS, "OP"),
    target: decodeInt(tokens[2], 0, 999999),
  };
}

function filterLines(kingdoms, tokens) {
  const { key, op, target } = parseFilter(tokens);
  const rows = select(kingdoms, key, op, target);
  const lines = rows.map((row) => `ROW ${row.kingdom.name} ${key}=${row.value}`);
  lines.push(`END FILTER count=${rows.length} key=${key} op=${op} value=${target}`);
  return lines;
}

function rankOrder(kingdoms) {
  return kingdoms.slice().sort((left, right) => power(right) - power(left) || left.name.localeCompare(right.name));
}

function leaderboardLines(kingdoms, limit) {
  if (limit < 1 || limit > MAX_RANK) throw new ArgError("RANGE");
  const taken = rankOrder(kingdoms).slice(0, limit);
  const lines = taken.map((kingdom, index) =>
    `RANK ${index + 1} ${kingdom.name} power=${power(kingdom)} troops=${totalTroops(kingdom)}`);
  lines.push(`END LEADERBOARD count=${taken.length}`);
  return lines;
}

module.exports = { FILTER_KEYS, FILTER_OPS, MAX_RANK, metricValue, matches, select, filterLines, rankOrder, leaderboardLines };
