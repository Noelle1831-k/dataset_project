"use strict";

const fs = require("fs");
const { InputError, tokenize } = require("./lexer");
const { createOperationEngine } = require("./ops");

const COMMANDS = new Set(["SIGN", "TRAIN", "TRADE", "MATCH", "ROLLBACK", "REPORT"]);

function route(engine, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) return null;
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "EXIT" || command === "QUIT") {
    if (args.length > 0) throw new InputError("BAD_SYNTAX");
    return { stop: true };
  }
  if (!COMMANDS.has(command)) throw new InputError("UNKNOWN");
  return { stop: false, line: engine.dispatch(command, args) };
}

function execute(text) {
  const engine = createOperationEngine();
  const output = [];
  for (const raw of text.split(/\r?\n/)) {
    try {
      const result = route(engine, raw);
      if (result === null) continue;
      if (result.stop) break;
      output.push(result.line);
    } catch (error) {
      output.push(`ERR ${error instanceof InputError ? error.code : "BAD_SYNTAX"}`);
    }
  }
  return output.length > 0 ? output.join("\n") + "\n" : "";
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  process.stdout.write(execute(text));
}

main();
