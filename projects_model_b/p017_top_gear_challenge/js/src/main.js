"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const search = require("./search");
const { createEngine } = require("./ops");

const EXIT_WORDS = ["EXIT", "QUIT"];

const HANDLERS = {
  INIT: (engine, fields) => engine.init(fields),
  REGISTER: (engine, fields) => engine.register(fields),
  MOVE: (engine, fields) => engine.move(fields),
  UNDO: (engine, fields) => engine.undo(fields),
  SCORE: (engine, fields) => engine.score(fields),
  LEADERBOARD: (engine, fields) => search.evaluateLeaderboard(engine, fields),
  STATE: (engine, fields) => engine.state(fields),
};

function handle(engine, command, fields) {
  const handler = HANDLERS[command];
  if (handler === undefined) {
    throw new lexer.Fault("UNKNOWN");
  }
  return handler(engine, fields);
}

function run(text) {
  const sink = [];
  const engine = createEngine();
  const lines = text.split("\n");
  for (const raw of lines) {
    try {
      const tokens = lexer.tokenize(raw);
      if (tokens.length === 0) {
        continue;
      }
      const command = lexer.commandOf(tokens);
      if (EXIT_WORDS.includes(command)) {
        if (tokens.length !== 1) {
          throw new lexer.Fault("SYNTAX");
        }
        return sink;
      }
      const emitted = handle(engine, command, lexer.fieldMap(tokens));
      for (const item of emitted) {
        sink.push(item);
      }
    } catch (err) {
      if (err instanceof lexer.Fault) {
        sink.push("ERR " + err.code);
      } else {
        sink.push("ERR SYNTAX");
      }
    }
  }
  return sink;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const sink = run(data);
  if (sink.length > 0) {
    process.stdout.write(sink.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
