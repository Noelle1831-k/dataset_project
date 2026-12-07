"use strict";

const fs = require("fs");
const lex = require("./lexer");
const metrics = require("./metrics");
const { createOperationEngine } = require("./ops");
const search = require("./search");

function handleTokens(engine, tokens) {
  const command = lex.decodeCommand(tokens[0]);
  if (command === "EXIT" || command === "QUIT") {
    return { ok: true, lines: [], stop: true };
  }
  if (command === "REGISTER") {
    return { ok: true, lines: engine.register(tokens), stop: false };
  }
  if (command === "LOG") {
    return { ok: true, lines: engine.log(tokens), stop: false };
  }
  if (command === "REMOVE") {
    return { ok: true, lines: engine.remove(tokens), stop: false };
  }
  if (command === "FILTER") {
    const query = search.decodeFilter(tokens);
    const lines = search.applyFilter(engine.registry, query.skill,
      query.minMinutes, query.minScore);
    return { ok: true, lines, stop: false };
  }
  if (command === "LEADERBOARD") {
    lex.requireArity(tokens, 2);
    const k = lex.decodeInt(tokens[1], 1, 100);
    return { ok: true, lines: search.buildLeaderboard(engine.registry, k), stop: false };
  }
  if (command === "REPORT") {
    lex.requireArity(tokens, 2);
    const lang = lex.decodeIdent(tokens[1]);
    return { ok: true, lines: metrics.renderReport(engine.registry, lang), stop: false };
  }
  if (command === "ROLLBACK") {
    lex.requireArity(tokens, 2);
    const steps = lex.decodeInt(tokens[1], 0, 1000);
    const undone = engine.journal.undo(engine.registry, steps);
    const lines = ["OK rolled_back=" + undone + " journal=" + engine.journal.size()
      + " entities=" + engine.registry.count()];
    return { ok: true, lines, stop: false };
  }
  throw new lex.LexError("BAD_CMD");
}

function run(text) {
  const engine = createOperationEngine();
  const rows = text.split(/\r?\n/);
  for (const raw of rows) {
    const tokens = lex.splitTokens(raw);
    if (tokens.length === 0) {
      continue;
    }
    let result;
    try {
      result = handleTokens(engine, tokens);
    } catch (err) {
      const code = err && typeof err.code === "string" ? err.code : "BAD_CMD";
      process.stdout.write("ERR " + code + "\n");
      continue;
    }
    if (result.stop) {
      break;
    }
    for (const line of result.lines) {
      process.stdout.write(line + "\n");
    }
  }
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { handleTokens, run };
