"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { createOperationEngine } = require("./ops");

function arity(tokens, expected) {
  if (tokens.length !== expected) {
    throw new lexer.LexError("SYNTAX");
  }
}

function route(engine, command, tokens) {
  if (command === "REGISTER") {
    arity(tokens, 4);
    return engine.register(
      lexer.decodeId(tokens[1]),
      lexer.decodeCategory(tokens[2]),
      lexer.decodeAmount(tokens[3])
    );
  }
  if (command === "UPDATE") {
    arity(tokens, 4);
    return engine.update(
      lexer.decodeId(tokens[1]),
      lexer.decodeCategory(tokens[2]),
      lexer.decodeAmount(tokens[3])
    );
  }
  if (command === "REMOVE") {
    arity(tokens, 2);
    return engine.remove(lexer.decodeId(tokens[1]));
  }
  if (command === "BUDGET") {
    arity(tokens, 3);
    return engine.budget(
      lexer.decodeCategory(tokens[1]),
      lexer.decodeAmount(tokens[2])
    );
  }
  if (command === "ROLLBACK") {
    arity(tokens, 2);
    return engine.rollback(lexer.decodeSteps(tokens[1]));
  }
  if (command === "REPORT") {
    if (tokens.length === 1) {
      return engine.report();
    }
    if (tokens.length === 2) {
      return engine.report(lexer.decodeCategory(tokens[1]));
    }
    throw new lexer.LexError("SYNTAX");
  }
  if (command === "LEADERBOARD") {
    if (tokens.length === 2) {
      return engine.leaderboard(lexer.decodeK(tokens[1]));
    }
    if (tokens.length === 3) {
      return engine.leaderboard(
        lexer.decodeK(tokens[1]), lexer.decodeCategory(tokens[2])
      );
    }
    throw new lexer.LexError("SYNTAX");
  }
  throw new lexer.LexError("UNKNOWN_COMMAND");
}

function run(input) {
  const engine = createOperationEngine();
  const lines = [];
  const rows = input.split(/\r?\n/);
  for (const line of rows) {
    const tokens = lexer.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    let output;
    try {
      const command = lexer.commandOf(tokens);
      if (command === "EXIT" || command === "QUIT") {
        arity(tokens, 1);
        lines.push("BYE");
        break;
      }
      output = route(engine, command, tokens);
    } catch (error) {
      const code = error instanceof lexer.LexError ? error.code : "BAD_ARG";
      output = ["ERR " + code];
    }
    for (const item of output) {
      lines.push(item);
    }
  }
  return lines.length > 0 ? lines.join("\n") + "\n" : "";
}

function main() {
  process.stdout.write(run(fs.readFileSync(0, "utf8")));
  return 0;
}

process.exitCode = main();
