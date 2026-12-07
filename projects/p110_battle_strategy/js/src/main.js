"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function initCommand(world, log, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARGS"];
  }
  const sectors = parser.parsePositive(tokens[1]);
  if (sectors === null || sectors > store.MAX_SECTORS) {
    return ["ERR SECTOR"];
  }
  const supply = parser.parseNonNegative(tokens[2]);
  if (supply === null || supply > 100000) {
    return ["ERR SUPPLY"];
  }
  store.resetWorld(world, sectors, supply);
  log.length = 0;
  return ["OK INIT " + sectors + " " + supply];
}

function stateCommand(world, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  const units = world.units.slice().sort(query.byId);
  const active = store.countStatus(world, store.ACTIVE);
  const defeated = store.countStatus(world, store.DEFEATED);
  const out = ["STATE " + world.sectors + " " + world.supplyLeft + " " +
    active + " " + defeated + " " + units.length];
  for (const unit of units) {
    out.push("U " + unit.id + " " + unit.name + " " + unit.power + " " +
      unit.sector + " " + store.STATUS_NAMES[unit.status]);
  }
  return out;
}

function handle(world, log, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return { lines: [], keepGoing: true };
  }
  const command = tokens[0].toUpperCase();
  if (command === "QUIT") {
    return { lines: [], keepGoing: false };
  }
  if (command === "INIT") {
    return { lines: initCommand(world, log, tokens), keepGoing: true };
  }
  if (!world.ready) {
    return { lines: ["ERR STATE"], keepGoing: true };
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return { lines: ["ERR ARGS"], keepGoing: true };
    }
    const left = history.undo(world, log);
    if (left === null) {
      return { lines: ["ERR UNDO_EMPTY"], keepGoing: true };
    }
    return { lines: ["OK UNDO " + left], keepGoing: true };
  }
  if (command === "STATE") {
    return { lines: stateCommand(world, tokens), keepGoing: true };
  }
  if (command === "QUERY") {
    return { lines: query.query(world, tokens), keepGoing: true };
  }
  if (command === "RANK") {
    return { lines: ranking.rank(world, tokens), keepGoing: true };
  }
  if (command === "STATS") {
    return { lines: analytics.stats(world, tokens), keepGoing: true };
  }
  let reply = null;
  if (command === "DEPLOY") {
    history.push(log, world);
    reply = mutations.deploy(world, tokens);
  } else if (command === "MOVE") {
    history.push(log, world);
    reply = mutations.move(world, tokens);
  } else if (command === "ACT") {
    history.push(log, world);
    reply = mutations.act(world, tokens);
  } else {
    return { lines: ["ERR UNKNOWN"], keepGoing: true };
  }
  if (reply.startsWith("ERR") && log.length > 0) {
    log.pop();
  }
  return { lines: [reply], keepGoing: true };
}

function main() {
  const world = store.newWorld();
  const log = [];
  const out = [];
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const result = handle(world, log, rows[i]);
    for (const line of result.lines) {
      out.push(line);
    }
    if (!result.keepGoing) {
      break;
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
