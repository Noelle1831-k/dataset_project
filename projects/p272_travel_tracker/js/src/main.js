"use strict";

const fs = require("fs");
const { Store } = require("./store");
const { History } = require("./history");
const { tokenize, validateAdd } = require("./parser");
const { applyAdd, routeUpdate, routeDelete } = require("./mutations");
const { parseFilter, renderList } = require("./query");
const { renderRank } = require("./ranking");
const { renderStats, renderPlan } = require("./analytics");

function execute(store, history, tokens) {
  const verb = tokens[0].toUpperCase();
  const argv = tokens.slice(1);
  if (verb === "QUIT") {
    return { lines: [], shouldQuit: true };
  }
  if (verb === "ADD") {
    const checked = validateAdd(argv);
    if (checked.error !== null) {
      return { lines: [checked.error], shouldQuit: false };
    }
    const error = applyAdd(store, history, checked.trip);
    if (error !== null) {
      return { lines: [error], shouldQuit: false };
    }
    return { lines: [`OK ADD ${checked.trip.id}`], shouldQuit: false };
  }
  if (verb === "UPDATE") {
    const error = routeUpdate(store, history, argv);
    if (error !== null) {
      return { lines: [error], shouldQuit: false };
    }
    return { lines: [`OK UPDATE ${argv[0]}`], shouldQuit: false };
  }
  if (verb === "DEL") {
    const error = routeDelete(store, history, argv);
    if (error !== null) {
      return { lines: [error], shouldQuit: false };
    }
    return { lines: [`OK DEL ${argv[0]}`], shouldQuit: false };
  }
  if (verb === "UNDO") {
    if (argv.length !== 0) {
      return { lines: ["ERR SYNTAX"], shouldQuit: false };
    }
    const result = history.undo(store);
    if (result.error !== null) {
      return { lines: [result.error], shouldQuit: false };
    }
    return { lines: [`OK UNDO ${result.id}`], shouldQuit: false };
  }
  if (verb === "LIST") {
    const filter = parseFilter(argv);
    if (filter.error !== null) {
      return { lines: [filter.error], shouldQuit: false };
    }
    return { lines: renderList(store, filter.mode, filter.value), shouldQuit: false };
  }
  if (verb === "RANK") {
    return { lines: renderRank(store, argv), shouldQuit: false };
  }
  if (verb === "STATS") {
    if (argv.length !== 0) {
      return { lines: ["ERR SYNTAX"], shouldQuit: false };
    }
    return { lines: [renderStats(store)], shouldQuit: false };
  }
  if (verb === "PLAN") {
    return { lines: renderPlan(store, argv), shouldQuit: false };
  }
  return { lines: ["ERR SYNTAX"], shouldQuit: false };
}

function run(text) {
  const store = new Store();
  const history = new History();
  const lines = text.split("\n");
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const outcome = execute(store, history, tokens);
    for (const line of outcome.lines) {
      console.log(line);
    }
    if (outcome.shouldQuit) {
      break;
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { execute, run };
