"use strict";
// Table-driven command router and the stdin -> stdout simulation loop.

const fs = require("fs");
const { createJournal } = require("./journal");
const { tokenize } = require("./lexer");
const {
  aggregates, renderError, renderFilter, renderRegister, renderRemove,
  renderReport, renderRollback, renderStatus,
} = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { filterPieces, parseSpec } = require("./search");

function makeMutation(engine, method, kind) {
  return function handle(cmd) {
    const result = method.call(engine, cmd);
    if (result.code !== null) {
      return { lines: [renderError(result.code)], stop: false };
    }
    let line;
    if (kind === "REGISTER") {
      line = renderRegister(result.data);
    } else if (kind === "PLACE" || kind === "ROTATE") {
      line = renderStatus(kind, result.data);
    } else if (kind === "REMOVE") {
      line = renderRemove(result.data);
    } else {
      line = renderRollback(result.data);
    }
    return { lines: [line], stop: false };
  };
}

function handleFilter(repo, cmd) {
  const parsed = parseSpec(cmd);
  if (parsed.code !== null) {
    return { lines: [renderError(parsed.code)], stop: false };
  }
  return { lines: renderFilter(filterPieces(repo, parsed.spec)), stop: false };
}

function handleReport(repo, cmd) {
  if (Object.keys(cmd.args).length > 0) {
    return { lines: [renderError("BAD_ARG")], stop: false };
  }
  const agg = aggregates(repo.pieces(), repo.counters());
  return { lines: [renderReport(agg)], stop: false };
}

function handleExit() {
  return { lines: [], stop: true };
}

function buildTable(repo, engine) {
  return {
    REGISTER: makeMutation(engine, engine.register, "REGISTER"),
    PLACE: makeMutation(engine, engine.place, "PLACE"),
    ROTATE: makeMutation(engine, engine.rotate, "ROTATE"),
    REMOVE: makeMutation(engine, engine.remove, "REMOVE"),
    ROLLBACK: makeMutation(engine, engine.rollback, "ROLLBACK"),
    FILTER: (cmd) => handleFilter(repo, cmd),
    REPORT: (cmd) => handleReport(repo, cmd),
    EXIT: handleExit,
    QUIT: handleExit,
  };
}

function run(text) {
  const repo = createRegistry();
  const journal = createJournal();
  const engine = createOperations(repo, journal);
  const table = buildTable(repo, engine);
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const cmd = tokenize(line);
    if (cmd === null) {
      console.log(renderError("SYNTAX"));
      continue;
    }
    const handler = table[cmd.name];
    if (handler === undefined) {
      console.log(renderError("UNKNOWN_CMD"));
      continue;
    }
    const result = handler(cmd);
    for (const output of result.lines) {
      console.log(output);
    }
    if (result.stop) {
      break;
    }
  }
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { run, buildTable };
