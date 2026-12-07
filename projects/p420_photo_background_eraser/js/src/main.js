"use strict";

const fs = require("fs");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

const HANDLERS = {
  INIT: mutations.opInit,
  SET: mutations.opSet,
  RECT: mutations.opRect,
  FLOOD: mutations.opFlood,
  CROP: mutations.opCrop,
};

function dispatch(engine, undo, cmd, args) {
  if (cmd === "UNDO") {
    if (history.rollback(undo, engine)) {
      return [true, "OK UNDO"];
    }
    return [false, "ERR EMPTY_HISTORY"];
  }
  if (cmd === "QUERY") {
    return query.opQuery(engine, args);
  }
  const handler = HANDLERS[cmd];
  if (handler === undefined) {
    return [false, "ERR UNKNOWN_CMD"];
  }
  const snap = history.capture(engine);
  const reply = handler(engine, args);
  if (reply[0]) {
    history.commit(undo, snap);
  }
  return reply;
}

function run(text) {
  const lines = text.split("\n");
  const out = [];
  const engine = new store.Engine();
  const undo = new history.History(parser.MAX_UNDO);
  let index = 0;
  while (index < lines.length) {
    const verdict = parser.parseLine(lines[index]);
    index += 1;
    if (verdict.kind === "skip") {
      continue;
    }
    if (verdict.kind === "quit") {
      break;
    }
    if (verdict.kind === "err") {
      out.push("ERR " + verdict.code);
      continue;
    }
    const reply = dispatch(engine, undo, verdict.cmd, verdict.nums);
    out.push(reply[1]);
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

main();
