"use strict";

const fs = require("fs");
const journal = require("./journal");
const lexer = require("./lexer");
const ops = require("./ops");
const registryModule = require("./registry");
const search = require("./search");

const STOP_COMMANDS = ["EXIT", "QUIT"];

function dispatch(engine, cmd, args) {
  if (STOP_COMMANDS.includes(cmd)) {
    return { ok: true, lines: [], stop: true };
  }
  let lines;
  if (cmd === "REGISTER") {
    lines = engine.register(args);
  } else if (cmd === "UPDATE") {
    lines = engine.update(args);
  } else if (cmd === "REMOVE") {
    lines = engine.remove(args);
  } else if (cmd === "PROBE") {
    lines = engine.probe(args);
  } else if (cmd === "QUIZ") {
    lines = engine.quiz(args);
  } else if (cmd === "ROLLBACK") {
    lines = engine.rollback(args);
  } else if (cmd === "REPORT") {
    lines = engine.report(args);
  } else if (cmd === "INSPECT") {
    lines = engine.inspect(args);
  } else if (cmd === "FILTER") {
    lines = search.runFilter(engine.registry, args);
  } else if (cmd === "LEADERBOARD") {
    lines = search.runLeaderboard(engine.registry, args);
  } else {
    lines = ["ERR UNKNOWN_CMD"];
  }
  return { ok: true, lines: lines, stop: false };
}

function handleLine(engine, raw) {
  try {
    const parsed = lexer.tokenize(raw);
    if (parsed === null) {
      return { ok: true, lines: [], stop: false };
    }
    return dispatch(engine, parsed.cmd, parsed.args);
  } catch (err) {
    return { ok: false, lines: [err.code || "ERR SYNTAX"], stop: false };
  }
}

function runStream(text) {
  const engine = ops.createEngine(registryModule.createRegistry(), journal.createJournal());
  const input = text.split("\n");
  const output = [];
  let index = 0;
  while (index < input.length) {
    const result = handleLine(engine, input[index]);
    index += 1;
    for (let i = 0; i < result.lines.length; i += 1) {
      output.push(result.lines[i]);
    }
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = runStream(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { dispatch, runStream, main };
