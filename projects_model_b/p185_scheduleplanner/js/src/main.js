"use strict";

const fs = require("fs");
const { ProtocolError, decodeInt, parseArgs, requireKeys, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { filterTasks, leaderboard } = require("./search");
const { rankLine, reportLine, taskLine } = require("./metrics");

function handleCommand(command, args, engine) {
  if (command === "REGISTER") {
    return { ok: true, lines: [engine.register(args)], stop: false };
  }
  if (command === "UPDATE") {
    return { ok: true, lines: [engine.update(args)], stop: false };
  }
  if (command === "REMOVE") {
    return { ok: true, lines: [engine.remove(args)], stop: false };
  }
  if (command === "ROLLBACK") {
    return { ok: true, lines: [engine.rollback(args)], stop: false };
  }
  if (command === "FILTER") {
    const selected = filterTasks(engine.registry.allTasks(), args);
    const lines = selected.map((task) => taskLine(task));
    lines.push(`FILTER count=${selected.length}`);
    return { ok: true, lines, stop: false };
  }
  if (command === "LEADERBOARD") {
    requireKeys(args, ["k"], []);
    const k = Object.hasOwn(args, "k") ? decodeInt(args, "k") : 5;
    if (k < 1 || k > 20) {
      throw new ProtocolError("DOMAIN");
    }
    const ranked = leaderboard(engine.registry.allTasks(), k);
    const lines = ranked.map((task, index) => rankLine(index + 1, task));
    lines.push(`LEADERBOARD count=${ranked.length}`);
    return { ok: true, lines, stop: false };
  }
  if (command === "REPORT") {
    requireKeys(args, [], []);
    return { ok: true, lines: [reportLine(engine.registry.allTasks())], stop: false };
  }
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length > 0) {
      throw new ProtocolError("ARG");
    }
    return { ok: true, lines: [], stop: true };
  }
  throw new ProtocolError("UNKNOWN_CMD");
}

function runText(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const engine = { registry, journal, ...operations };
  const output = [];
  for (const raw of text.split(/\r?\n/)) {
    if (raw.trim().length === 0) {
      continue;
    }
    const tokens = tokenize(raw);
    try {
      const args = parseArgs(tokens.slice(1));
      const result = handleCommand(tokens[0], args, engine);
      output.push(...result.lines);
      if (result.stop) {
        break;
      }
    } catch (error) {
      if (!(error instanceof ProtocolError)) {
        throw error;
      }
      output.push(`ERR ${error.code}`);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = runText(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handleCommand, runText, main };
