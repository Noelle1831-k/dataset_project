"use strict";

const fs = require("fs");

const { decodeCommand } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { filterRunners, leaderboard } = require("./search");
const { renderFilter, renderInspect, renderReport, summarize } = require("./metrics");

const REPORT_DEFAULT_TOP = 5;

function normalize(result) {
  return {
    ok: result.ok,
    lines: result.lines === undefined ? [] : result.lines,
    stop: false,
    code: result.code,
  };
}

function dispatch(engine, registry, command, args) {
  switch (command) {
    case "DEPLOY":
      return normalize(engine.deploy(args.runner, args.class, args.pace, args.health));
    case "TICK":
      return normalize(engine.tick(args.n));
    case "RESTOCK":
      return normalize(engine.restock(args.runner, args.units));
    case "ENGAGE":
      return normalize(engine.engage(args.runner, args.zombies));
    case "ROLLBACK":
      return normalize(engine.rollback(args.steps));
    case "FILTER": {
      const hits = filterRunners(registry.all(), args);
      return { ok: true, lines: renderFilter(hits), stop: false };
    }
    case "REPORT": {
      const top = args.top === undefined ? REPORT_DEFAULT_TOP : args.top;
      const runners = registry.all();
      return { ok: true, lines: renderReport(summarize(runners), leaderboard(runners, top)), stop: false };
    }
    case "INSPECT": {
      const runner = registry.get(args.runner);
      if (runner === null) {
        return { ok: false, lines: [], stop: false, code: "NOT_FOUND" };
      }
      return { ok: true, lines: [renderInspect(runner)], stop: false };
    }
    case "EXIT":
    case "QUIT":
      return { ok: true, lines: [], stop: true };
    default:
      return { ok: false, lines: [], stop: false, code: "UNKNOWN_COMMAND" };
  }
}

function handleLine(engine, registry, line) {
  const decoded = decodeCommand(line);
  if (decoded.error !== null) {
    const failure = { ok: false, lines: [], stop: false, code: decoded.error };
    return failure;
  }
  return dispatch(engine, registry, decoded.command, decoded.args);
}

function run(input) {
  const registry = createRegistry();
  const engine = createEngine(registry, createJournal());
  for (const raw of input.split("\n")) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const result = handleLine(engine, registry, line);
    if (!result.ok) {
      console.log(`ERR ${result.code}`);
      continue;
    }
    if (result.stop) {
      break;
    }
    for (const out of result.lines) {
      console.log(out);
    }
  }
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { run, dispatch, handleLine };
