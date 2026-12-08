"use strict";

const fs = require("fs");
const { LexError, decodeFields, tokenizeLine } = require("./lexer");
const { report } = require("./metrics");
const { createOperationEngine, requireTrack } = require("./ops");
const { leaderboard, query } = require("./search");

function dispatch(engine, command, args) {
  if (command === "EXIT") return null;
  const handlers = {
    REGISTER: engine.register, APPEND: engine.append,
    UPDATE: engine.update, REMOVE: engine.remove,
    ROLLBACK: engine.rollback,
  };
  if (Object.prototype.hasOwnProperty.call(handlers, command)) {
    return handlers[command](args);
  }
  if (command === "QUERY") return query(args, engine.registry.ordered());
  if (command === "LEADERBOARD") return leaderboard(args, engine.registry.ordered());
  if (command === "REPORT") {
    if (!Object.prototype.hasOwnProperty.call(args, "id")) {
      throw new LexError("SYNTAX");
    }
    return [report(requireTrack(engine.registry, args.id))];
  }
  throw new LexError("CMD");
}

function handleLine(engine, line) {
  try {
    const decoded = tokenizeLine(line);
    const args = decodeFields(decoded.fields);
    return dispatch(engine, decoded.command, args);
  } catch (error) {
    const code = error && typeof error.code === "string" ? error.code : "ARG";
    return [`ERR ${code}`];
  }
}

function main() {
  const engine = createOperationEngine();
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split(/\r?\n/)) {
    if (line.trim().length === 0) continue;
    const lines = handleLine(engine, line);
    if (lines === null) break;
    for (const rendered of lines) console.log(rendered);
  }
}

main();
