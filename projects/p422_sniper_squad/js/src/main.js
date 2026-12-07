"use strict";

// Command router and stdin -> stdout execution loop. EOF/QUIT exit 0.

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(game, toks) {
  const name = toks[0].toUpperCase();
  if (name === "INIT") {
    return mutations.cmdInit(game, toks);
  }
  if (name === "SPAWN") {
    return mutations.cmdSpawn(game, toks);
  }
  if (name === "SHOT") {
    return mutations.cmdShot(game, toks);
  }
  if (name === "UNDO") {
    return history.cmdUndo(game, toks);
  }
  if (name === "QUERY") {
    return query.cmdQuery(game, toks);
  }
  if (name === "RANK") {
    return ranking.cmdRank(game, toks);
  }
  if (name === "STATUS") {
    return query.cmdStatus(game, toks);
  }
  if (name === "STATS") {
    return analytics.cmdStats(game, toks);
  }
  return ["ERR UNKNOWN_CMD"];
}

function run(text) {
  const game = new store.Game();
  const lines = [];
  const raw = text.split("\n");
  for (let i = 0; i < raw.length; i += 1) {
    const toks = parser.tokens(raw[i]);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0].toUpperCase() === "QUIT") {
      if (toks.length !== 1) {
        lines.push("ERR BAD_ARGS");
        continue;
      }
      lines.push("BYE");
      return lines;
    }
    const produced = dispatch(game, toks);
    for (let j = 0; j < produced.length; j += 1) {
      lines.push(produced[j]);
    }
  }
  return lines;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run(text);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
