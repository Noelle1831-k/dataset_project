"use strict";

const fs = require("fs");
const { CommandError, idArg, requireKeys, tokenize } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { filterEntities, rankEntities } = require("./search");
const {
  renderCreated, renderFilter, renderInspect, renderLeaderboard,
  renderRemoved, renderRollback, renderTransposed
} = require("./metrics");

function inspectCommand(engine, params) {
  requireKeys(params, ["id"], ["id"]);
  return renderInspect(engine.registry.require(idArg(params)));
}

function dispatch(engine, verb, params) {
  if (verb === "CREATE") {
    return renderCreated(engine.create(params));
  }
  if (verb === "TRANSPOSE") {
    return renderTransposed(engine.transpose(params));
  }
  if (verb === "REMOVE") {
    return renderRemoved(engine.remove(params));
  }
  if (verb === "ROLLBACK") {
    return renderRollback(engine.rollback(params));
  }
  if (verb === "FILTER") {
    return renderFilter(filterEntities(engine.registry, params));
  }
  if (verb === "LEADERBOARD") {
    const ranked = rankEntities(engine.registry, params);
    return renderLeaderboard(ranked.matches, ranked.top, ranked.limit);
  }
  if (verb === "INSPECT") {
    return inspectCommand(engine, params);
  }
  throw new CommandError("SYNTAX");
}

function main() {
  const engine = createOperationEngine();
  const output = [];
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const rawLine of lines) {
    if (rawLine.trim() === "") {
      continue;
    }
    try {
      const { verb, params } = tokenize(rawLine);
      if (verb === "EXIT" || verb === "QUIT") {
        break;
      }
      const rendered = dispatch(engine, verb, params);
      for (const line of rendered) {
        output.push(line);
      }
    } catch (error) {
      if (error instanceof CommandError) {
        output.push(`ERR ${error.code}`);
      } else {
        output.push("ERR INTERNAL");
      }
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
