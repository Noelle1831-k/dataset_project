"use strict";

// Command table router and the stdin line loop.

const fs = require("fs");

const { DEFAULT_FOCUS, DEFAULT_MAXHP } = require("./domain");
const { createJournal, applyRollback } = require("./journal");
const { parseLine, validateArgs, argInt } = require("./lexer");
const { renderFilter, renderStats } = require("./metrics");
const { NOT_INIT, applyRoom, applyEnter, applyHint, applySolve } = require("./ops");
const { createRegistry } = require("./registry");
const { selectRooms } = require("./search");

function handleInit(registry, journal, args) {
  const maxhp = argInt(args, "maxhp", DEFAULT_MAXHP);
  const focus = argInt(args, "focus", DEFAULT_FOCUS);
  registry.reset(maxhp, focus);
  journal.clear();
  return "OK INIT maxhp=" + maxhp + " focus=" + focus + " hp=" + registry.player.hp;
}

function dispatch(registry, journal, cmd, args) {
  if (cmd === "EXIT" || cmd === "QUIT") return { lines: ["OK BYE"], stop: true };
  if (cmd === "INIT") return { lines: [handleInit(registry, journal, args)], stop: false };
  if (cmd === "ROOM") return { lines: [applyRoom(registry, journal, args)], stop: false };
  if (cmd === "ENTER") return { lines: [applyEnter(registry, journal, args)], stop: false };
  if (cmd === "HINT") return { lines: [applyHint(registry, journal, args)], stop: false };
  if (cmd === "SOLVE") return { lines: [applySolve(registry, journal, args)], stop: false };
  if (!registry.isInit()) return { lines: [NOT_INIT], stop: false };
  if (cmd === "ROLLBACK") {
    return { lines: [applyRollback(registry, journal, argInt(args, "n", 1))], stop: false };
  }
  if (cmd === "FILTER") {
    return { lines: renderFilter(selectRooms(registry, args)), stop: false };
  }
  if (cmd === "STATS") return { lines: renderStats(registry), stop: false };
  return { lines: ["ERR SYNTAX unknown_cmd=" + cmd], stop: false };
}

function processLine(registry, journal, line) {
  const parsed = parseLine(line);
  if (parsed === null) return { lines: [], stop: false };
  if (parsed.error !== undefined) return { lines: [parsed.error], stop: false };
  const error = validateArgs(parsed.cmd, parsed.args);
  if (error !== null) return { lines: [error], stop: false };
  return dispatch(registry, journal, parsed.cmd, parsed.args);
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const output = [];
  const rawLines = text.split(/\r?\n/);
  for (const raw of rawLines) {
    const line = raw.trim();
    if (!line) continue;
    const result = processLine(registry, journal, line);
    for (const text of result.lines) output.push(text);
    if (result.stop) break;
  }
  return output;
}

const visible = run(fs.readFileSync(0, "utf8"));
if (visible.length > 0) {
  process.stdout.write(visible.join("\n") + "\n");
}
