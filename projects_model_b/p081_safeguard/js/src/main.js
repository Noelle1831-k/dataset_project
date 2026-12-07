"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const registryModule = require("./registry");
const journalModule = require("./journal");
const opsModule = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

const TERMINATORS = ["EXIT", "QUIT"];

function fail(code) {
  return { ok: false, lines: ["ERR " + code], stop: false };
}

function runRank(state, fields) {
  const shapeErr = lexer.checkShape(fields, search.RANK_FIELDS, []);
  if (shapeErr !== null) {
    return fail(shapeErr);
  }
  const parsed = search.parseBounds(fields);
  if (parsed.err !== null) {
    return fail(parsed.err);
  }
  const board = search.rank(
    state.registry.ordered(),
    parsed.bounds.type,
    parsed.bounds.minposture,
    parsed.bounds.maxrisk,
    parsed.bounds.k
  );
  return { ok: true, lines: search.render(board.rows, board.total), stop: false };
}

function runRollback(state, fields) {
  const shapeErr = lexer.checkShape(fields, ["steps"], ["steps"]);
  if (shapeErr !== null) {
    return fail(shapeErr);
  }
  const steps = lexer.decodeInt(fields.steps);
  if (steps === null) {
    return fail("ARG");
  }
  if (steps < domain.STEPS_MIN || steps > domain.STEPS_MAX) {
    return fail("RANGE");
  }
  if (state.journal.isEmpty()) {
    return fail("EMPTY");
  }
  if (steps > state.journal.depth()) {
    return fail("RANGE");
  }
  const replayed = journalModule.replay(state.journal, state.registry, steps);
  state.engine.bumpSeq();
  return {
    ok: true,
    lines: [`ROLLBACK steps=${replayed} seq=${state.engine.currentSeq()}`],
    stop: false,
  };
}

function runReport(state, fields) {
  const shapeErr = lexer.checkShape(fields, [], []);
  if (shapeErr !== null) {
    return fail(shapeErr);
  }
  const summary = metrics.evaluateMetrics(state.registry.ordered());
  return { ok: true, lines: metrics.renderReport(summary), stop: false };
}

function dispatch(state, tokens) {
  const routes = {
    ENROLL: state.engine.enroll,
    UPDATE: state.engine.update,
    THREAT: state.engine.threat,
    SCAN: state.engine.scan,
    RANK: (fields) => runRank(state, fields),
    ROLLBACK: (fields) => runRollback(state, fields),
    REPORT: (fields) => runReport(state, fields),
  };
  const handler = routes[tokens.command];
  if (handler === undefined) {
    return fail("SYNTAX");
  }
  return handler(tokens.fields);
}

function runCli(input) {
  const output = [];
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  const engine = opsModule.createEngine(registry, journal);
  const state = { engine, registry, journal };
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = lexer.tokenize(line);
    if (tokens === null) {
      output.push("ERR SYNTAX");
      continue;
    }
    if (TERMINATORS.indexOf(tokens.command) >= 0) {
      if (Object.keys(tokens.fields).length > 0) {
        output.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    const result = dispatch(state, tokens);
    for (let j = 0; j < result.lines.length; j += 1) {
      output.push(result.lines[j]);
    }
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = runCli(input);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { runCli, dispatch };
