"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const historyModule = require("./history");
const query = require("./query");
const analytics = require("./analytics");

const MAX_DIM = 64;

function doState(arena) {
  return ["OK STATE " + arena.tick + " " + arena.fighters.length + " " + arena.aliveCount()
    + " " + arena.sumHp() + " " + arena.sumArmor() + " " + arena.kills];
}

function runLine(arena, hist, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "INIT") {
    parser.requireArity(args, 2);
    const width = parser.parseBounded(args[0], 1, MAX_DIM);
    const height = parser.parseBounded(args[1], 1, MAX_DIM);
    arena.reset(width, height);
    hist.clear();
    return ["OK INIT " + width + " " + height];
  }
  if (cmd === "ADD") {
    return mutations.doAdd(arena, hist, args);
  }
  if (cmd === "MOVE") {
    return mutations.doMove(arena, hist, args);
  }
  if (cmd === "ATTACK") {
    return mutations.doAttack(arena, hist, args);
  }
  if (cmd === "PICKUP") {
    return mutations.doPickup(arena, hist, args);
  }
  if (cmd === "UNDO") {
    return historyModule.doUndo(arena, hist, args);
  }
  if (cmd === "QUERY") {
    return query.doQuery(arena, args);
  }
  if (cmd === "STATE") {
    parser.requireArity(args, 0);
    return doState(arena);
  }
  if (cmd === "STATS") {
    parser.requireArity(args, 0);
    return analytics.doStats(arena);
  }
  throw new parser.CmdError("CMD");
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (err) {
    text = "";
  }
  const arena = new store.Arena();
  const hist = new historyModule.History();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.splitTokens(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const cmd = tokens[0];
    if (cmd === "QUIT") {
      if (tokens.length !== 1) {
        console.log("ERR SYNTAX");
        continue;
      }
      console.log("OK BYE");
      return;
    }
    if (cmd !== "INIT" && !arena.ready) {
      console.log("ERR STATE");
      continue;
    }
    try {
      const out = runLine(arena, hist, tokens);
      for (const line of out) {
        console.log(line);
      }
    } catch (err) {
      if (err instanceof parser.CmdError) {
        console.log("ERR " + err.code);
      } else {
        console.log("ERR CMD");
      }
    }
  }
}

main();
