"use strict";

const fs = require("fs");
const { LexError, decodeLine, parseIntBounded, parseText } = require("./lexer");
const { createEngine } = require("./ops");

function enforceKeys(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      throw new LexError("SYNTAX");
    }
  }
}

function handle(engine, command, args) {
  if (command === "INIT") {
    enforceKeys(args, ["width", "shields"]);
    const width = parseIntBounded(args, "width", 5, 20);
    const shields = parseIntBounded(args, "shields", 0, 10);
    return engine.initialize(width, shields);
  }
  if (command === "SPAWN") {
    enforceKeys(args, ["kind", "x", "hp"]);
    const kind = parseText(args, "kind", engine.kinds);
    const x = parseIntBounded(args, "x", 0, 999);
    const hp = parseIntBounded(args, "hp", 1, 5);
    return engine.spawn(kind, x, hp);
  }
  if (command === "MOVE") {
    enforceKeys(args, ["delta"]);
    return engine.move(parseIntBounded(args, "delta", -3, 3));
  }
  if (command === "FIRE") {
    enforceKeys(args, ["id"]);
    return engine.fire(parseIntBounded(args, "id", 1, 9999));
  }
  if (command === "STEP") {
    enforceKeys(args, ["n"]);
    return engine.step(parseIntBounded(args, "n", 1, 20));
  }
  if (command === "ROLLBACK") {
    enforceKeys(args, ["steps"]);
    return engine.rollback(parseIntBounded(args, "steps", 1, 20));
  }
  if (command === "REPORT") {
    enforceKeys(args, ["view", "kind", "n"]);
    let view = "state";
    let kind = undefined;
    let limit = 5;
    if (Object.prototype.hasOwnProperty.call(args, "view")) {
      view = parseText(args, "view", ["STATE", "ROSTER", "STATS", "TOP"]).toLowerCase();
    }
    if (Object.prototype.hasOwnProperty.call(args, "kind")) {
      kind = parseText(args, "kind", engine.kinds);
    }
    if (Object.prototype.hasOwnProperty.call(args, "n")) {
      limit = parseIntBounded(args, "n", 1, 20);
    }
    return engine.report(view, kind, limit);
  }
  throw new LexError("CMD");
}

function run() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    if (!raw.trim()) continue;
    try {
      const request = decodeLine(raw);
      if (request.command === "EXIT" || request.command === "QUIT") {
        return 0;
      }
      const lines = handle(engine, request.command, request.args);
      for (const line of lines) {
        console.log(line);
      }
    } catch (error) {
      if (error instanceof LexError) {
        console.log(`ERR ${error.code}`);
      } else {
        console.log("ERR ARG");
      }
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { run, handle, enforceKeys };
