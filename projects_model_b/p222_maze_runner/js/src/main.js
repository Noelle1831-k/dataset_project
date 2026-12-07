"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const search = require("./search");

function route(engine, command, args) {
  if (!lexer.COMMANDS.includes(command)) {
    return ops.failure("UNKNOWN");
  }
  const kv = lexer.parseKeyvals(args);
  if (kv === null) {
    return ops.failure("BAD_ARG");
  }
  if (command === "INIT") {
    return engine.handleInit(kv);
  }
  if (command === "MOVE") {
    return engine.handleMove(kv);
  }
  if (command === "COLLECT") {
    return engine.handleCollect(kv);
  }
  if (command === "UNDO") {
    return engine.handleUndo(kv);
  }
  if (command === "QUERY") {
    return search.runQuery(engine.registry, kv);
  }
  if (args.length > 0) {
    return ops.failure("BAD_ARG");
  }
  if (!engine.registry.ready) {
    return ops.failure("NO_INIT");
  }
  if (command === "STATE") {
    return ops.success(metrics.renderState(engine.registry));
  }
  if (command === "SCORE") {
    return ops.success(metrics.renderScore(engine.registry));
  }
  return ops.success(metrics.renderStats(engine.registry));
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = ops.createEngine();
  const output = [];
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const raw = lines[i];
    if (lexer.isBlank(raw)) {
      continue;
    }
    const parsed = lexer.splitCommand(lexer.tokenize(raw));
    if (lexer.EXIT_WORDS.includes(parsed.command)) {
      break;
    }
    const result = route(engine, parsed.command, parsed.args);
    for (let j = 0; j < result.lines.length; j += 1) {
      output.push(result.lines[j]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { route, main };
