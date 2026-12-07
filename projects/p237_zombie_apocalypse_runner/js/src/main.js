"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { ParseError, parseCommand, tokenize } = require("./parser");
const { World } = require("./store");

const MUTATING = ["INIT", "MOVE", "ACT", "STEP", "EXTRACT"];

function dispatch(world, tokens) {
  const verb = parseCommand(tokens);
  if (MUTATING.indexOf(verb) >= 0) {
    history.push(world);
    try {
      if (verb === "INIT") {
        return mutations.cmdInit(world, tokens);
      }
      if (verb === "MOVE") {
        return mutations.cmdMove(world, tokens);
      }
      if (verb === "ACT") {
        return mutations.cmdAct(world, tokens);
      }
      if (verb === "STEP") {
        return mutations.cmdStep(world, tokens);
      }
      return mutations.cmdExtract(world, tokens);
    } catch (err) {
      if (err instanceof ParseError) {
        history.discard(world);
      }
      throw err;
    }
  }
  if (verb === "UNDO") {
    return history.cmdUndo(world, tokens);
  }
  if (verb === "STATE") {
    return query.cmdState(world, tokens);
  }
  if (verb === "QUERY") {
    return query.cmdQuery(world, tokens);
  }
  if (verb === "RANK") {
    return ranking.cmdRank(world, tokens);
  }
  if (verb === "STATS") {
    return analytics.cmdStats(world, tokens);
  }
  throw new ParseError("CMD");
}

function run(input) {
  const world = new World();
  const out = [];
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    try {
      out.push(dispatch(world, tokens));
    } catch (err) {
      if (err instanceof ParseError) {
        out.push("ERR " + err.code);
      } else {
        throw err;
      }
    }
  }
  return out.join("\n");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const result = run(input);
  if (result.length > 0) {
    process.stdout.write(result + "\n");
  }
}

main();
