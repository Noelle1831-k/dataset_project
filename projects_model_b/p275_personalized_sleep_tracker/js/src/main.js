"use strict";
const fs = require("fs");
const { ProtocolError, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine, handleRegister, handleLog, handleUpdate, handleRemove,
  handleRollback } = require("./ops");
const { handleQuery } = require("./search");
const { handleReport } = require("./metrics");
function dispatch(engine, command, pairs) {
  if (command === "REGISTER") return [handleRegister(engine, pairs)];
  if (command === "LOG") return [handleLog(engine, pairs)];
  if (command === "UPDATE") return [handleUpdate(engine, pairs)];
  if (command === "REMOVE") return [handleRemove(engine, pairs)];
  if (command === "ROLLBACK") return [handleRollback(engine, pairs)];
  if (command === "QUERY") return handleQuery(engine.registry, pairs);
  if (command === "REPORT") return handleReport(engine.registry, pairs);
  throw new ProtocolError("ERR UNKNOWN");
}
function run() {
  const registry = createRegistry();
  const journal = createJournal();
  journal.capture(registry);
  const engine = createEngine(registry, journal);
  const output = [];
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (const raw of lines) {
    if (raw.trim() === "") continue;
    try {
      const { command, pairs } = tokenize(raw);
      if (command === "EXIT" || command === "QUIT") {
        if (Object.keys(pairs).length !== 0) throw new ProtocolError("ERR SYNTAX");
        break;
      }
      output.push(...dispatch(engine, command, pairs));
    } catch (error) {
      output.push(error instanceof ProtocolError ? error.code : "ERR INTERNAL");
    }
  }
  process.stdout.write(output.length === 0 ? "" : output.join("\n") + "\n");
}
run();
