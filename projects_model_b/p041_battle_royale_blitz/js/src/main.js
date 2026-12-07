"use strict";

const fs = require("fs");
const { LexError, parseLine } = require("./lexer");
const { DomainError } = require("./domain");
const { createEngine } = require("./ops");

function dispatch(engine, command, args) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length) throw new LexError("SYNTAX");
    return { lines: "", stop: true };
  }
  if (command === "INIT") return { lines: engine.initMatch(args), stop: false };
  if (command === "REGISTER") return { lines: engine.register(args), stop: false };
  if (command === "ACT") return { lines: engine.act(args), stop: false };
  if (command === "ZONE") return { lines: engine.zone(args), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(args), stop: false };
  if (command === "QUERY") return { lines: engine.query(args), stop: false };
  throw new LexError("SYNTAX");
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  for (const raw of input.split(/\r?\n/)) {
    try {
      const parsed = parseLine(raw);
      if (!parsed) continue;
      const result = dispatch(engine, parsed.command, parsed.args);
      if (result.lines) process.stdout.write(`${result.lines}\n`);
      if (result.stop) break;
    } catch (error) {
      if (error instanceof LexError || error instanceof DomainError) {
        process.stdout.write(`ERR ${error.code}\n`);
      } else {
        process.stdout.write("ERR ARG\n");
      }
    }
  }
  return 0;
}

if (require.main === module) process.exitCode = run();
