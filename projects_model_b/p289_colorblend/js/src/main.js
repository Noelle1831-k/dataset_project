"use strict";

const fs = require("fs");
const { LexFailure, parseInteger, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { alertTag, createOperationEngine } = require("./ops");
const { filterStops, leaderboard, renderIds } = require("./search");
const { evaluateMetrics, renderAggregate, renderEntity } = require("./metrics");

function route(engine, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "CREATE") return engine.create(args);
  if (command === "UPDATE") return engine.update(args);
  if (command === "REMOVE") return engine.remove(args);
  if (command === "ROLLBACK") return engine.rollback(args);
  if (command === "FILTER") {
    const chosen = filterStops(engine.registry.values(), args);
    return `FILTER count=${chosen.length} ids=${renderIds(chosen)}`;
  }
  if (command === "LEADERBOARD") {
    if (args.length !== 1) throw new LexFailure("BAD_ARITY");
    const amount = parseInteger(args[0], 0, 1000);
    const top = leaderboard(engine.registry.values(), amount);
    return `LEADERBOARD count=${top.length} ids=${renderIds(top)}`;
  }
  if (command === "REPORT") {
    if (args.length === 0) {
      return renderAggregate(evaluateMetrics(engine.registry.opacities()));
    }
    if (args.length !== 1) throw new LexFailure("BAD_ARITY");
    const entity = engine.registry.get(args[0]);
    return renderEntity(entity, alertTag(entity));
  }
  throw new LexFailure("UNKNOWN_CMD");
}

function run(source) {
  const registry = createRegistry();
  const engine = createOperationEngine(registry);
  const lines = source.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) continue;
    const head = tokens[0].toUpperCase();
    if (head === "EXIT" || head === "QUIT") break;
    let output;
    try {
      output = route(engine, tokens);
    } catch (error) {
      output = error instanceof LexFailure ? `ERR ${error.code}` : "ERR INTERNAL";
    }
    process.stdout.write(output + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run(fs.readFileSync(0, "utf8"));
}

module.exports = { route, run };
