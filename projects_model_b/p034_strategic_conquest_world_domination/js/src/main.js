"use strict";

const fs = require("fs");
const { LexError, parseLine } = require("./lexer");
const { renderReport } = require("./metrics");
const { createEngine, makeErr, makeOk } = require("./ops");
const { handleFilter, handleLeaderboard } = require("./search");

function handleReport(engine) {
  if (!engine.initialized) return makeErr("NOT_INIT");
  return makeOk(renderReport(engine.registry, engine.gold, engine.turn, engine.faction));
}

function dispatch(engine, verb, args) {
  if (verb === "INIT") return engine.init(args);
  if (verb === "RECRUIT") return engine.recruit(args);
  if (verb === "MARCH") return engine.march(args);
  if (verb === "FORTIFY") return engine.fortify(args);
  if (verb === "TICK") return engine.tick(args);
  if (verb === "ROLLBACK") return engine.rollback(args);
  if (verb === "INSPECT") return engine.inspect(args);
  if (verb === "FILTER") {
    args.registry = engine.registry;
    return handleFilter(args);
  }
  if (verb === "LEADERBOARD") {
    args.registry = engine.registry;
    return handleLeaderboard(args);
  }
  if (verb === "REPORT") return handleReport(engine);
  return makeErr("UNKNOWN_CMD");
}

function run(text, out) {
  const engine = createEngine();
  for (const raw of String(text).split(/\r?\n/)) {
    let parsed;
    try {
      parsed = parseLine(raw);
    } catch (err) {
      if (err instanceof LexError && err.code !== "EMPTY") out.push(`ERR ${err.code}`);
      else if (!(err instanceof LexError)) out.push("ERR INTERNAL");
      continue;
    }
    if (parsed.verb === "EXIT" || parsed.verb === "QUIT") {
      out.push("BYE");
      return;
    }
    try {
      const result = dispatch(engine, parsed.verb, parsed.args);
      if (result.ok) out.push(...result.lines);
      else out.push(`ERR ${result.code}`);
    } catch (err) {
      if (err instanceof LexError) out.push(`ERR ${err.code}`);
      else out.push("ERR INTERNAL");
    }
  }
}

function main() {
  const out = [];
  run(fs.readFileSync(0, "utf8"), out);
  if (out.length) process.stdout.write(`${out.join("\n")}\n`);
}

if (require.main === module) main();
module.exports = { run, dispatch, handleReport };
