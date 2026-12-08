"use strict";
const fs = require("fs");
const { createJournal } = require("./journal");
const { parsePairs } = require("./lexer");
const { errorLine, formatLeaderboard, formatReport } = require("./metrics");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { decodeLeaderboard } = require("./search");

const HANDLERS = {
  REGISTER: (engine, pairs) => engine.register(pairs),
  CAPTION: (engine, pairs) => engine.caption(pairs),
  REVISE: (engine, pairs) => engine.revise(pairs),
  REMOVE: (engine, pairs) => engine.remove(pairs),
  ROLLBACK: (engine, pairs) => engine.rollback(pairs),
};

function renderResult(result) {
  if (!result.ok) return errorLine(result.error);
  if (result.data !== undefined) return formatReport(result.data);
  return result.line;
}

function handleLine(engine, registry, raw) {
  const parsed = parsePairs(raw);
  if (!parsed.cmd) return { ok: true, lines: [], stop: false };
  if (parsed.cmd === "EXIT" || parsed.cmd === "QUIT") {
    return { ok: true, lines: [], stop: true };
  }
  if (parsed.error) {
    return { ok: false, lines: [errorLine(parsed.error)], stop: false };
  }
  if (parsed.cmd === "LEADERBOARD") {
    const found = decodeLeaderboard(parsed.pairs, registry);
    if (found.error) {
      return { ok: false, lines: [errorLine(found.error)], stop: false };
    }
    return { ok: true, lines: formatLeaderboard(found.selected), stop: false };
  }
  if (parsed.cmd === "REPORT") {
    const result = engine.report(parsed.pairs);
    return { ok: result.ok, lines: [renderResult(result)], stop: false };
  }
  const handler = HANDLERS[parsed.cmd];
  if (handler === undefined) {
    return { ok: false, lines: [errorLine("CMD")], stop: false };
  }
  const result = handler(engine, parsed.pairs);
  return { ok: result.ok, lines: [renderResult(result)], stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const raw of input.split(/\r?\n/)) {
    try {
      const result = handleLine(engine, registry, raw);
      output.push(...result.lines);
      if (result.stop) break;
    } catch (error) {
      output.push(errorLine("STATE"));
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) {
  run();
}

module.exports = { handleLine, run };
