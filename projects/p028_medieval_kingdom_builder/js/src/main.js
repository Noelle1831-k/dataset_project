"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { isName, isType, parsePositive, tokenize } = require("./parser");
const { COST, Kingdom, MAX_BUILDINGS, MAX_LEVEL } = require("./store");

const DEFAULT_RANK = 5;
const MAX_TICKS = 1000;

function doInit(state, tokens) {
  if (tokens.length !== 4) {
    return [state, ["ERR ARG"]];
  }
  const values = [];
  for (let i = 1; i < tokens.length; i += 1) {
    const value = parsePositive(tokens[i]);
    if (value === null) {
      return [state, ["ERR ARG"]];
    }
    values.push(value);
  }
  const kingdom = new Kingdom(values[0], values[1], values[2]);
  const line =
    `OK INIT gold=${kingdom.gold} food=${kingdom.food} stone=${kingdom.stone} ` +
    "tick=0 buildings=0";
  return [kingdom, [line]];
}

function doBuild(kingdom, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const name = tokens[1];
  const kind = tokens[2];
  if (!isName(name) || !isType(kind)) {
    return ["ERR ARG"];
  }
  if (kingdom.find(name) >= 0) {
    return ["ERR DUP"];
  }
  if (kingdom.buildings.length >= MAX_BUILDINGS) {
    return ["ERR RANGE"];
  }
  const base = COST[kind];
  if (!mutations.canPay(kingdom, base[0], base[1], base[2])) {
    return ["ERR RESOURCE"];
  }
  history.capture(kingdom, "BUILD");
  const error = mutations.build(kingdom, name, kind);
  if (error !== null) {
    history.dropLast(kingdom);
    return [`ERR ${error}`];
  }
  const line =
    `OK BUILD ${name} ${kind} level=1 cost=${base[0]},${base[1]},${base[2]} ` +
    `gold=${kingdom.gold} food=${kingdom.food} stone=${kingdom.stone}`;
  return [line];
}

function doUpgrade(kingdom, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const name = tokens[1];
  const index = kingdom.find(name);
  if (index < 0) {
    return ["ERR MISSING"];
  }
  const building = kingdom.buildings[index];
  if (building.level >= MAX_LEVEL) {
    return ["ERR MAXLEVEL"];
  }
  const cost = mutations.upgradeCost(building);
  if (!mutations.canPay(kingdom, cost[0], cost[1], cost[2])) {
    return ["ERR RESOURCE"];
  }
  history.capture(kingdom, "UPGRADE");
  const error = mutations.upgrade(kingdom, name);
  if (error !== null) {
    history.dropLast(kingdom);
    return [`ERR ${error}`];
  }
  const line =
    `OK UPGRADE ${name} level=${building.level} ` +
    `cost=${cost[0]},${cost[1]},${cost[2]} ` +
    `gold=${kingdom.gold} food=${kingdom.food} stone=${kingdom.stone}`;
  return [line];
}

function doDemolish(kingdom, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const name = tokens[1];
  const index = kingdom.find(name);
  if (index < 0) {
    return ["ERR MISSING"];
  }
  const building = kingdom.buildings[index];
  const refund = [
    Math.floor(building.invGold / 2),
    Math.floor(building.invFood / 2),
    Math.floor(building.invStone / 2),
  ];
  history.capture(kingdom, "DEMOLISH");
  const error = mutations.demolish(kingdom, name);
  if (error !== null) {
    history.dropLast(kingdom);
    return [`ERR ${error}`];
  }
  const line =
    `OK DEMOLISH ${name} refund=${refund[0]},${refund[1]},${refund[2]} ` +
    `buildings=${kingdom.buildings.length}`;
  return [line];
}

function doTick(kingdom, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const count = parsePositive(tokens[1]);
  if (count === null || count < 1 || count > MAX_TICKS) {
    return ["ERR RANGE"];
  }
  history.capture(kingdom, "TICK");
  mutations.tick(kingdom, count);
  const line =
    `OK TICK n=${count} tick=${kingdom.tick} gold=${kingdom.gold} ` +
    `food=${kingdom.food} stone=${kingdom.stone} prestige=${kingdom.prestige} ` +
    `defense=${kingdom.defense} army=${kingdom.army}`;
  return [line];
}

function doUndo(kingdom, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARG"];
  }
  const label = history.undo(kingdom);
  if (label === null) {
    return ["ERR NOHISTORY"];
  }
  return [`OK UNDO ${label} tick=${kingdom.tick} buildings=${kingdom.buildings.length}`];
}

function dispatch(kingdom, tokens) {
  const command = tokens[0];
  if (command === "BUILD") {
    return doBuild(kingdom, tokens);
  }
  if (command === "UPGRADE") {
    return doUpgrade(kingdom, tokens);
  }
  if (command === "DEMOLISH") {
    return doDemolish(kingdom, tokens);
  }
  if (command === "TICK") {
    return doTick(kingdom, tokens);
  }
  if (command === "UNDO") {
    return doUndo(kingdom, tokens);
  }
  if (command === "STATE") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    const score = ranking.kingdomScore(kingdom, ranking.scoreBuilding);
    return [query.stateLine(kingdom, score)];
  }
  if (command === "LIST") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return query.listLines(kingdom, ranking.scoreBuilding);
  }
  if (command === "RANK") {
    if (tokens.length > 2) {
      return ["ERR ARG"];
    }
    let limit = DEFAULT_RANK;
    if (tokens.length === 2) {
      limit = parsePositive(tokens[1]);
      if (limit === null) {
        return ["ERR ARG"];
      }
    }
    return ranking.rankLines(kingdom, limit, ranking.scoreBuilding);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return analytics.statsLines(kingdom);
  }
  return ["ERR CMD"];
}

function run(text) {
  let kingdom = null;
  const out = [];
  for (const raw of text.split("\n")) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    let messages = [];
    if (tokens[0] === "INIT") {
      const result = doInit(kingdom, tokens);
      kingdom = result[0];
      messages = result[1];
    } else if (kingdom === null) {
      messages = ["ERR INIT"];
    } else {
      messages = dispatch(kingdom, tokens);
    }
    for (const message of messages) {
      out.push(message);
    }
  }
  return out;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = run(input);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
}

main();
