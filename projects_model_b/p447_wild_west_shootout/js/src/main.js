"use strict";

const fs = require("fs");
const { scoreOf } = require("./domain");
const {
  LexError, commandAndArgs, parseInteger, requireKeys,
} = require("./lexer");
const { renderFilter, renderLeaderboard } = require("./metrics");
const { buildEngine } = require("./ops");
const { filterEntries, leaderboard } = require("./search");

function handle(command, args, engine) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length > 0) throw new LexError("SYNTAX");
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    requireKeys(args, ["id", "name", "role", "hp", "ammo", "acc", "bounty"],
      ["weapon"]);
    const entity = engine.operations.register(args);
    return {
      lines: [`OK REGISTER ${entity.ident} role=${entity.role} `
        + `score=${scoreOf(entity)}`],
      stop: false,
    };
  }
  if (command === "ENGAGE") {
    requireKeys(args, ["id", "target", "weapon", "shots", "distance"]);
    const result = engine.operations.engage(args);
    return {
      lines: [`OK ENGAGE ${result.attacker.ident}->${result.target.ident} `
        + `shots=${result.shots} hits=${result.hits} damage=${result.damage} `
        + `target_hp=${result.target.hp} status=${result.target.status}`],
      stop: false,
    };
  }
  if (command === "UPDATE") {
    requireKeys(args, ["id", "field", "value"]);
    const result = engine.operations.update(args);
    return {
      lines: [`OK UPDATE ${result.entity.ident} ${result.field}=${result.value}`],
      stop: false,
    };
  }
  if (command === "REMOVE") {
    requireKeys(args, ["id"]);
    const entity = engine.operations.remove(args);
    return { lines: [`OK REMOVE ${entity.ident}`], stop: false };
  }
  if (command === "ROLLBACK") {
    requireKeys(args, ["steps"]);
    const steps = parseInteger(args.steps, 1, 100);
    const remaining = engine.operations.rollback(steps);
    return {
      lines: [`OK ROLLBACK steps=${steps} remaining=${remaining}`],
      stop: false,
    };
  }
  if (command === "FILTER") {
    requireKeys(args, [], ["role", "weapon", "status", "min_hp", "max_hp",
      "sort", "order", "limit"]);
    return { lines: renderFilter(filterEntries(engine.registry.all(), args)), stop: false };
  }
  if (command === "LEADERBOARD") {
    requireKeys(args, ["metric"], ["limit"]);
    const metric = args.metric.toLowerCase();
    const limit = parseInteger(args.limit || "5", 1, 50);
    return {
      lines: renderLeaderboard(metric, leaderboard(engine.registry.all(), metric, limit)),
      stop: false,
    };
  }
  throw new LexError("CMD");
}

function run() {
  const engine = buildEngine();
  const text = fs.readFileSync(0, "utf8");
  for (const raw of text.split(/\r?\n/)) {
    try {
      const parsed = commandAndArgs(raw);
      if (parsed === null) continue;
      const result = handle(parsed.command, parsed.args, engine);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    } catch (error) {
      if (error && typeof error.code === "string") {
        console.log(`ERR ${error.code}`);
      } else {
        console.log("ERR INTERNAL");
      }
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { handle, run };
