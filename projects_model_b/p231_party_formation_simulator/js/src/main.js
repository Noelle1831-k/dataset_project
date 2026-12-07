"use strict";

const fs = require("fs");
const { DomainError } = require("./domain");
const { decodeInt, parseLine } = require("./lexer");
const { renderRank } = require("./metrics");
const { checkKeys, createEngine } = require("./ops");
const { rankParties } = require("./search");

const EXIT_COMMANDS = new Set(["EXIT", "QUIT"]);

function dispatch(engine, command, args) {
  const table = {
    REGISTER: (input) => engine.register(input),
    FORM: (input) => engine.form(input),
    UPDATE: (input) => engine.update(input),
    REMOVE: (input) => engine.remove(input),
    EVAL: (input) => engine.evaluate(input),
    ROLLBACK: (input) => engine.rollback(input),
  };
  if (command === "RANK") {
    checkKeys(args, ["top"], ["top"]);
    const limit = decodeInt(args.top, 1, 1000);
    return renderRank(rankParties(engine.parties, engine.registry, limit));
  }
  const handler = table[command];
  if (handler === undefined) {
    throw new DomainError("ERR UNKNOWN");
  }
  return handler(args);
}

function handleLine(engine, line) {
  if (line.trim() === "") {
    return { ok: true, lines: [], stop: false };
  }
  try {
    const parsed = parseLine(line);
    if (EXIT_COMMANDS.has(parsed.command)) {
      return { ok: true, lines: [], stop: true };
    }
    return {
      ok: true,
      lines: dispatch(engine, parsed.command, parsed.args),
      stop: false,
    };
  } catch (error) {
    const code = error && typeof error.code === "string" ? error.code : "ERR ARG";
    return { ok: false, lines: [code], stop: false };
  }
}

function run(input) {
  const engine = createEngine();
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const result = handleLine(engine, line);
    for (const output of result.lines) {
      console.log(output);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, handleLine, run };
