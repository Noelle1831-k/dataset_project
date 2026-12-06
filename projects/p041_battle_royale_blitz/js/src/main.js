"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MIN_SIDE = 2;
const MAX_SIDE = 64;

function initArena(args) {
  if (args.length !== 1) {
    return { arena: null, line: "ERR BAD_ARGS" };
  }
  const n = parser.parseIntStrict(args[0]);
  if (n === null) {
    return { arena: null, line: "ERR BAD_ARGS" };
  }
  if (n < MIN_SIDE || n > MAX_SIDE) {
    return { arena: null, line: "ERR RANGE" };
  }
  return { arena: store.newArena(n), line: "OK INIT " + String(n) };
}

function stateLine(a) {
  return "STATE " + String(a.n) + " " + String(a.zw) + " " + String(a.zh) + " " +
    String(store.countAlive(a)) + " " + String(a.kills) + " " + String(history.depth(a));
}

function route(a, name, args) {
  if (name === "INIT") {
    const res = initArena(args);
    if (res.arena === null) {
      return [a, [res.line]];
    }
    return [res.arena, [res.line]];
  }
  if (name === "SPAWN") {
    return [a, [mutations.doSpawn(a, args)]];
  }
  if (name === "LOOT") {
    return [a, [mutations.doLoot(a, args)]];
  }
  if (name === "MOVE") {
    return [a, [mutations.doMove(a, args)]];
  }
  if (name === "ZONE") {
    return [a, [mutations.doZone(a, args)]];
  }
  if (name === "ATTACK") {
    return [a, [mutations.doAttack(a, args)]];
  }
  if (name === "SQUAD") {
    return [a, [mutations.doSquad(a, args)]];
  }
  if (name === "UNDO") {
    return [a, [history.undo(a, args)]];
  }
  if (name === "RANK") {
    return [a, ranking.doRank(a, args)];
  }
  if (name === "STATE") {
    if (a === null) {
      return [a, ["ERR NO_INIT"]];
    }
    if (args.length !== 0) {
      return [a, ["ERR BAD_ARGS"]];
    }
    return [a, [stateLine(a)]];
  }
  if (name === "STATS") {
    if (a === null) {
      return [a, ["ERR NO_INIT"]];
    }
    if (args.length !== 0) {
      return [a, ["ERR BAD_ARGS"]];
    }
    return [a, analytics.statsReport(a)];
  }
  return [a, ["ERR UNKNOWN"]];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  let arena = null;
  const out = [];
  for (const raw of lines) {
    const parsed = parser.parseCmd(raw);
    if (parsed.name === null) {
      continue;
    }
    if (parsed.name === "QUIT" || parsed.name === "EOF") {
      break;
    }
    const res = route(arena, parsed.name, parsed.args);
    arena = res[0];
    for (const line of res[1]) {
      out.push(line);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
