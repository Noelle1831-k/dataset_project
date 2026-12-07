"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const SPECIAL_KINDS = ["flurry", "heavy", "sweep"];

function readRange(text, low, high) {
  const value = parser.parseIntStrict(text);
  if (value === null) {
    return [null, "ARG"];
  }
  if (value < low || value > high) {
    return [null, "RANGE"];
  }
  return [value, null];
}

function handleInit(world, tokens) {
  if (!parser.expectTokens(tokens, 4, 4)) {
    return ["ERR SYNTAX"];
  }
  let value = readRange(tokens[1], 1, 5);
  if (value[1] !== null) {
    return ["ERR " + value[1]];
  }
  const level = value[0];
  value = readRange(tokens[2], 50, 200);
  if (value[1] !== null) {
    return ["ERR " + value[1]];
  }
  const maxHp = value[0];
  value = readRange(tokens[3], 0, 120);
  if (value[1] !== null) {
    return ["ERR " + value[1]];
  }
  const energy = value[0];
  store.resetWorld(world, level, maxHp, energy);
  return ["OK " + level + " " + maxHp + " " + energy];
}

function handleQuery(world, tokens) {
  if (!parser.expectTokens(tokens, 2, 3)) {
    return ["ERR SYNTAX"];
  }
  const mode = tokens[1].toLowerCase();
  let arg = 0;
  if (mode === "all" || mode === "alive") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
  } else if (mode === "tier") {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const value = readRange(tokens[2], 1, 3);
    if (value[1] !== null) {
      return ["ERR " + value[1]];
    }
    arg = value[0];
  } else if (mode === "hp") {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const value = readRange(tokens[2], 0, 500);
    if (value[1] !== null) {
      return ["ERR " + value[1]];
    }
    arg = value[0];
  } else if (mode === "name") {
    if (tokens.length !== 3 || !parser.isIdentifier(tokens[2])) {
      return ["ERR SYNTAX"];
    }
    arg = tokens[2];
  } else {
    return ["ERR SYNTAX"];
  }
  return query.runQuery(world, mode, arg);
}

function dispatch(world, tokens) {
  const cmd = tokens[0].toUpperCase();
  if (cmd === "INIT") {
    return handleInit(world, tokens);
  }
  if (!world.initialized) {
    return ["ERR STATE"];
  }
  if (cmd === "SPAWN") {
    if (!parser.expectTokens(tokens, 6, 6)) {
      return ["ERR SYNTAX"];
    }
    if (!parser.isIdentifier(tokens[1]) || !parser.isName(tokens[2])) {
      return ["ERR ARG"];
    }
    const hp = readRange(tokens[3], 1, 500);
    if (hp[1] !== null) {
      return ["ERR " + hp[1]];
    }
    const atk = readRange(tokens[4], 1, 80);
    if (atk[1] !== null) {
      return ["ERR " + atk[1]];
    }
    const tier = readRange(tokens[5], 1, 3);
    if (tier[1] !== null) {
      return ["ERR " + tier[1]];
    }
    const result = mutations.spawn(world, tokens[1], tokens[2], hp[0], atk[0], tier[0]);
    if (result[0] !== null) {
      return ["ERR " + result[0]];
    }
    return [result[1]];
  }
  if (cmd === "STRIKE") {
    if (!parser.expectTokens(tokens, 3, 3)) {
      return ["ERR SYNTAX"];
    }
    const combo = readRange(tokens[2], 1, 8);
    if (combo[1] !== null) {
      return ["ERR " + combo[1]];
    }
    const result = mutations.strike(world, tokens[1], combo[0]);
    if (result[0] !== null) {
      return ["ERR " + result[0]];
    }
    return [result[1]];
  }
  if (cmd === "GUARD") {
    if (!parser.expectTokens(tokens, 3, 3)) {
      return ["ERR SYNTAX"];
    }
    const shield = readRange(tokens[2], 0, 40);
    if (shield[1] !== null) {
      return ["ERR " + shield[1]];
    }
    const result = mutations.guard(world, tokens[1], shield[0]);
    if (result[0] !== null) {
      return ["ERR " + result[0]];
    }
    return [result[1]];
  }
  if (cmd === "SPECIAL") {
    if (!parser.expectTokens(tokens, 3, 3)) {
      return ["ERR SYNTAX"];
    }
    const kind = tokens[2].toLowerCase();
    if (SPECIAL_KINDS.indexOf(kind) < 0) {
      return ["ERR ARG"];
    }
    const result = mutations.special(world, tokens[1], kind);
    if (result[0] !== null) {
      return ["ERR " + result[0]];
    }
    return [result[1]];
  }
  if (cmd === "UNDO") {
    if (!parser.expectTokens(tokens, 2, 2)) {
      return ["ERR SYNTAX"];
    }
    const count = readRange(tokens[1], 1, 64);
    if (count[1] !== null) {
      return ["ERR " + count[1]];
    }
    const applied = history.undo(world, count[0]);
    if (applied === 0) {
      return ["ERR NOUNDO"];
    }
    return ["UNDO " + applied + " " + world.score];
  }
  if (cmd === "QUERY") {
    return handleQuery(world, tokens);
  }
  if (cmd === "RANK") {
    if (!parser.expectTokens(tokens, 2, 2)) {
      return ["ERR SYNTAX"];
    }
    const k = readRange(tokens[1], 1, 48);
    if (k[1] !== null) {
      return ["ERR " + k[1]];
    }
    return ranking.rank(world, k[0]);
  }
  if (cmd === "STATS") {
    if (!parser.expectTokens(tokens, 1, 1)) {
      return ["ERR SYNTAX"];
    }
    return analytics.stats(world);
  }
  return ["ERR SYNTAX"];
}

function main() {
  const world = store.newWorld();
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenizeLine(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const output = dispatch(world, tokens);
    for (let j = 0; j < output.length; j += 1) {
      process.stdout.write(output[j] + "\n");
    }
  }
  return 0;
}

process.exitCode = main();
