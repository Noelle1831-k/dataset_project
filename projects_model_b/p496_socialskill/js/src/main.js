"use strict";

const fs = require("fs");
const domain = require("./domain");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { ProtocolError, tokenize, parsePairs, parseInteger, validId } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");

function handleCommand(tokens, engine) {
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) throw new ProtocolError("ARGS");
    return { ok: true, lines: [], stop: true };
  }
  if (command === "REGISTER") {
    const args = parsePairs(tokens.slice(1), ["id", "name", "focus"]);
    return { ok: true, lines: engine.register(args), stop: false };
  }
  if (command === "PRACTICE") {
    const args = parsePairs(tokens.slice(1), ["id", "skill", "points"]);
    return { ok: true, lines: engine.practice(args), stop: false };
  }
  if (command === "GOAL") {
    const args = parsePairs(tokens.slice(1), ["id", "skill", "target"]);
    return { ok: true, lines: engine.goal(args), stop: false };
  }
  if (command === "ROLLBACK") {
    const args = parsePairs(tokens.slice(1), [], ["steps"]);
    return { ok: true, lines: engine.rollback(args), stop: false };
  }
  if (command === "REPORT") {
    const args = parsePairs(tokens.slice(1), ["id"]);
    return { ok: true, lines: metrics.evaluateMetrics(engine.registry, validId(args.id)), stop: false };
  }
  if (command === "LEADERBOARD") {
    const args = parsePairs(tokens.slice(1), ["skill"], ["limit"]);
    if (!domain.SKILLS.includes(args.skill)) throw new ProtocolError("VALUE");
    const limit = parseInteger(args.limit === undefined ? "5" : args.limit);
    if (limit < 1 || limit > 50) throw new ProtocolError("RANGE");
    return { ok: true, lines: search.evaluateLeaderboard(engine.registry, args.skill, limit), stop: false };
  }
  if (command === "MATCH") {
    const args = parsePairs(tokens.slice(1), ["id"]);
    return { ok: true, lines: search.findMatch(engine.registry, validId(args.id)), stop: false };
  }
  throw new ProtocolError("CMD");
}

function run() {
  const registry = createRegistry();
  const engine = createOperationEngine(registry, createJournal());
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const raw of lines) {
    if (raw.trim().length === 0) continue;
    try {
      const result = handleCommand(tokenize(raw), engine);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    } catch (error) {
      if (error instanceof ProtocolError) console.log("ERR " + error.code);
      else throw error;
    }
  }
}

if (require.main === module) run();

module.exports = { handleCommand, run };
