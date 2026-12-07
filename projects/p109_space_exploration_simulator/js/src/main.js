"use strict";

// stdin -> stdout command router for the space exploration simulator.

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

const KNOWN = ["BUILD", "RESEARCH", "COLONY", "RAID", "UNDO", "QUERY", "STATS"];

function cmdInit(game, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const credits = parser.parseStrictInt(tokens[1], 0, 1000000);
  const fuel = parser.parseStrictInt(tokens[2], 0, 1000000);
  if (credits === null || fuel === null) {
    return "ERR ARG";
  }
  store.reset(game, credits, fuel);
  return "OK INIT credits=" + credits + " fuel=" + fuel;
}

function dispatch(game, tokens) {
  const verb = parser.upper(tokens[0]);
  if (verb === "QUIT") {
    return null;
  }
  if (verb === "INIT") {
    return cmdInit(game, tokens);
  }
  if (KNOWN.indexOf(verb) < 0) {
    return "ERR SYNTAX";
  }
  if (!game.ready) {
    return "ERR STATE";
  }
  if (verb === "BUILD") {
    return mutations.cmdBuild(game, tokens);
  }
  if (verb === "RESEARCH") {
    return mutations.cmdResearch(game, tokens);
  }
  if (verb === "COLONY") {
    return mutations.cmdColony(game, tokens);
  }
  if (verb === "RAID") {
    return mutations.cmdRaid(game, tokens);
  }
  if (verb === "UNDO") {
    if (tokens.length !== 1) {
      return "ERR SYNTAX";
    }
    return history.cmdUndo(game);
  }
  if (verb === "QUERY") {
    return query.cmdQuery(game, tokens);
  }
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  return analytics.statsLine(game);
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const game = new store.Game();
  for (const raw of lines) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(game, tokens);
    if (result === null) {
      break;
    }
    if (Array.isArray(result)) {
      for (const line of result) {
        console.log(line);
      }
    } else {
      console.log(result);
    }
  }
}

main();
