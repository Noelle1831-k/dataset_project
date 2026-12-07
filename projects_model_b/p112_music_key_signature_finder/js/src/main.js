"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { createEngine } = require("./ops");

function customError(error) {
  if (error && error.cliCode) return error;
  return lexer.createCliError("ARG");
}

function handleRegister(engine, fields) {
  lexer.requireFields(fields, ["id", "notes"], []);
  return engine.register(lexer.decodeId(fields.id), lexer.decodeNotes(fields.notes));
}

function handleUpdate(engine, fields) {
  lexer.requireFields(fields, ["id", "notes"], []);
  return engine.update(lexer.decodeId(fields.id), lexer.decodeNotes(fields.notes));
}

function handleRemove(engine, fields) {
  lexer.requireFields(fields, ["id"], []);
  return engine.remove(lexer.decodeId(fields.id));
}

function handleAnalyze(engine, fields) {
  lexer.requireFields(fields, ["id"], []);
  return engine.analyze(lexer.decodeId(fields.id));
}

function handleFilter(engine, fields) {
  lexer.requireFields(fields, [], ["mode", "key", "min_confidence"]);
  const mode = "mode" in fields ? lexer.decodeMode(fields.mode) : null;
  const tonic = "key" in fields ? lexer.decodeTonic(fields.key) : null;
  const threshold = "min_confidence" in fields ? lexer.decodeInteger(fields.min_confidence, 0, 10000) : 0;
  return engine.filterTracks(mode, tonic, threshold);
}

function handleLeaderboard(engine, fields) {
  lexer.requireFields(fields, ["n"], ["mode"]);
  const mode = "mode" in fields ? lexer.decodeMode(fields.mode) : null;
  return engine.leaderboard(lexer.decodeInteger(fields.n, 1, 20), mode);
}

function handleRollback(engine, fields) {
  lexer.requireFields(fields, ["steps"], []);
  return engine.rollback(lexer.decodeInteger(fields.steps, 1, 10000));
}

function dispatch(engine, command, fields) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(fields).length) throw lexer.createCliError("SYNTAX");
    return null;
  }
  const routes = {
    REGISTER: handleRegister,
    UPDATE: handleUpdate,
    REMOVE: handleRemove,
    ANALYZE: handleAnalyze,
    FILTER: handleFilter,
    LEADERBOARD: handleLeaderboard,
    ROLLBACK: handleRollback,
  };
  const handler = routes[command];
  if (!handler) throw lexer.createCliError("SYNTAX");
  return handler(engine, fields);
}

function main() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    try {
      const parsed = lexer.tokenizeLine(lines[index]);
      if (parsed === null) continue;
      const output = dispatch(engine, parsed.command, parsed.fields);
      if (output === null) break;
      for (const line of output) process.stdout.write(line + "\n");
    } catch (error) {
      process.stdout.write(customError(error).line() + "\n");
    }
  }
  return 0;
}

main();
