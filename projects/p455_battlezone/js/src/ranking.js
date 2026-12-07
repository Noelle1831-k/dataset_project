"use strict";

const { EngineError, parseIntStrict } = require("./parser");
const query = require("./query");
const store = require("./store");

const TEAM_CHOICES = ["ALL", "A", "B"];
const TYPE_CHOICES = ["ALL", "LT", "MT", "HT"];

function parseFilter(token, choices, code) {
  const value = token.toUpperCase();
  if (!choices.includes(value)) {
    throw new EngineError(code);
  }
  return value;
}

function compareTanks(left, right) {
  if (left.kills !== right.kills) {
    return right.kills - left.kills;
  }
  if (left.damage !== right.damage) {
    return right.damage - left.damage;
  }
  if (left.hp !== right.hp) {
    return right.hp - left.hp;
  }
  if (left.id < right.id) {
    return -1;
  }
  return left.id > right.id ? 1 : 0;
}

function rankTanks(state, args) {
  if (args.length < 1 || args.length > 3) {
    throw new EngineError("SYNTAX");
  }
  store.requireReady(state);
  const limit = parseIntStrict(args[0], 0, 200);
  let team = "ALL";
  let type = "ALL";
  if (args.length >= 2) {
    team = parseFilter(args[1], TEAM_CHOICES, "TEAM");
  }
  if (args.length === 3) {
    type = parseFilter(args[2], TYPE_CHOICES, "TYPE");
  }
  const candidates = query.selectTanks(state, team, type);
  candidates.sort(compareTanks);
  const shown = candidates.slice(0, limit);
  const lines = [];
  let position = 1;
  for (let i = 0; i < shown.length; i += 1) {
    const tank = shown[i];
    lines.push(`RANK ${position} ${tank.id} ${tank.team} ${tank.type} ` +
      `${tank.kills} ${tank.damage} ${tank.hp}`);
    position += 1;
  }
  lines.push(`END RANK ${shown.length}`);
  return lines.join("\n");
}

module.exports = { rankTanks, compareTanks, parseFilter };
