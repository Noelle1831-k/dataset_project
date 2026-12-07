"use strict";

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registryModule = require("./registry");
const journalModule = require("./journal");
const search = require("./search");

// Read-only probes stay outside the mutation engine.
function handleInspect(registry, args) {
  if (args.length !== 1) {
    return { code: "E_ARGS", lines: [] };
  }
  const key = lexer.resolveId(args[0]);
  if (key === null) {
    return { code: "E_ID", lines: [] };
  }
  const layer = registry.find(key);
  if (layer === null) {
    return { code: "E_NOT_FOUND", lines: [] };
  }
  return { code: null, lines: [metrics.renderLayerLine(layer)] };
}

function handleRank(registry, args) {
  if (args.length !== 1) {
    return { code: "E_ARGS", lines: [] };
  }
  const limit = lexer.parseInteger(args[0], 1, domain.RANK_MAX);
  if (limit === null) {
    return { code: "E_RANGE", lines: [] };
  }
  return { code: null, lines: search.renderLeaderboard(registry, limit) };
}

function dispatch(engine, tokens) {
  const name = lexer.commandName(tokens[0]);
  if (name === "EXIT" || name === "QUIT") {
    return { lines: [], stop: true };
  }
  const args = tokens.slice(1);
  let result = null;
  if (name === "CREATE") {
    result = engine.create(args);
  } else if (name === "STROKE") {
    result = engine.stroke(args);
  } else if (name === "FILTER") {
    result = engine.filter(args);
  } else if (name === "REMOVE") {
    result = engine.remove(args);
  } else if (name === "ROLLBACK") {
    result = engine.rollback(args);
  } else if (name === "INSPECT") {
    result = handleInspect(engine.registry, args);
  } else if (name === "RANK") {
    result = handleRank(engine.registry, args);
  } else {
    return { lines: ["ERR E_CMD"], stop: false };
  }
  if (result.code !== null) {
    return { lines: ["ERR " + result.code], stop: false };
  }
  return { lines: result.lines, stop: false };
}

function run() {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  const engine = ops.createEngine(registry, journal);
  engine.registry = registry;
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split("\n");
  const output = [];
  for (let index = 0; index < rows.length; index += 1) {
    const tokens = lexer.splitLine(rows[index]);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(engine, tokens);
    for (let cursor = 0; cursor < result.lines.length; cursor += 1) {
      output.push(result.lines[cursor]);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run();
