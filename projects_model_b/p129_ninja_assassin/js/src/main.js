"use strict";

const fs = require("fs");
const { LexError, tokenize } = require("./lexer");
const { createOperations } = require("./ops");
const { runFilter, runLeaderboard } = require("./search");
const { runReport } = require("./metrics");

function handleLine(engine, line) {
  const [cmd, tokens] = tokenize(line);
  if (cmd === "EXIT" || cmd === "QUIT") {
    if (Object.keys(tokens).length > 0) throw new LexError("SYNTAX");
    return { ok: true, lines: [], stop: true };
  }
  if (cmd === "REGISTER") return { ok: true, lines: engine.register(tokens), stop: false };
  if (cmd === "UPDATE") return { ok: true, lines: engine.update(tokens), stop: false };
  if (cmd === "REMOVE") return { ok: true, lines: engine.remove(tokens), stop: false };
  if (cmd === "ROLLBACK") return { ok: true, lines: engine.rollback(tokens), stop: false };
  if (cmd === "FILTER") return { ok: true, lines: runFilter(engine.registry.all(), tokens), stop: false };
  if (cmd === "LEADERBOARD") return { ok: true, lines: runLeaderboard(engine.registry.all(), tokens), stop: false };
  if (cmd === "REPORT") {
    if (Object.keys(tokens).length > 0) throw new LexError("SYNTAX");
    return { ok: true, lines: runReport(engine.registry.all(), engine.journal.depth()), stop: false };
  }
  throw new LexError("CMD");
}

function serve() {
  const engine = createOperations();
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const raw of input.split(/\r?\n/)) {
    if (raw.trim().length === 0) continue;
    try {
      const result = handleLine(engine, raw);
      for (const line of result.lines) output.push(line);
      if (result.stop) break;
    } catch (error) {
      output.push(`ERR ${error instanceof LexError ? error.code : "INTERNAL"}`);
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

serve();

module.exports = { handleLine, serve };
