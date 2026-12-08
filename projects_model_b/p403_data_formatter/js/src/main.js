"use strict";

const fs = require("fs");
const { ProtocolError, tokenize } = require("./lexer");
const { createEngine } = require("./ops");

function buildHandlers(engine) {
  return {
    DEFINE: (params) => engine.define(params),
    APPEND: (params) => engine.append(params),
    FILTER: (params) => engine.filter(params),
    FORMAT: (params) => engine.format(params),
    ROLLBACK: (params) => engine.rollback(params),
    REPORT: (params) => engine.report(params),
    LEADERBOARD: (params) => engine.leaderboard(params),
  };
}

function invoke(handler, params) {
  try {
    return { ok: true, lines: handler(params), stop: false };
  } catch (error) {
    const code = error instanceof ProtocolError ? error.code : "SYNTAX";
    return { ok: false, code, lines: [`ERR ${code}`], stop: false };
  }
}

function runText(text) {
  const engine = createEngine();
  const handlers = buildHandlers(engine);
  const output = [];
  for (const rawLine of text.split(/\r?\n/)) {
    if (rawLine.trim().length === 0) continue;
    let parsed;
    try {
      parsed = tokenize(rawLine);
    } catch (error) {
      output.push(`ERR ${error instanceof ProtocolError ? error.code : "SYNTAX"}`);
      continue;
    }
    if (parsed === null) continue;
    const { command, params } = parsed;
    if (command === "EXIT" || command === "QUIT") {
      if (Object.keys(params).length > 0) {
        output.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    const handler = handlers[command];
    if (handler === undefined) {
      output.push("ERR SYNTAX");
      continue;
    }
    const result = invoke(handler, params);
    output.push(...result.lines);
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = runText(input);
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) process.exitCode = main();

module.exports = { runText };
