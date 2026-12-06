"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

const QUIT_SIGNAL = " QUIT";

function handle(store, line) {
  const tokens = parser.splitLine(line);
  if (tokens.length === 0) {
    return null;
  }
  const cmd = tokens[0];
  if (cmd === "ADDPLACE") {
    if (tokens.length !== 4) {
      return "ERR SYNTAX";
    }
    const pid = parser.parseId(tokens[1]);
    const name = parser.parseWord(tokens[2]);
    if (pid === null || name === null) {
      return "ERR ARG";
    }
    const category = parser.parseCategory(tokens[3]);
    if (category === null) {
      return "ERR CATEGORY";
    }
    return mutations.addPlace(store, pid, name, category);
  }
  if (cmd === "ADDROUTE") {
    if (tokens.length !== 5) {
      return "ERR SYNTAX";
    }
    const src = parser.parseId(tokens[1]);
    const dst = parser.parseId(tokens[2]);
    const minutes = parser.parseInteger(tokens[3], 1, parser.MAX_MINUTES);
    if (src === null || dst === null || minutes === null) {
      return "ERR ARG";
    }
    const mode = parser.parseMode(tokens[4]);
    if (mode === null) {
      return "ERR MODE";
    }
    if (src === dst) {
      return "ERR SELF_ROUTE";
    }
    return mutations.addRoute(store, src, dst, minutes, mode);
  }
  if (cmd === "DELPLACE") {
    if (tokens.length !== 2) {
      return "ERR SYNTAX";
    }
    const pid = parser.parseId(tokens[1]);
    if (pid === null) {
      return "ERR ARG";
    }
    return mutations.delPlace(store, pid);
  }
  if (cmd === "MARK") {
    if (tokens.length !== 3) {
      return "ERR SYNTAX";
    }
    const pid = parser.parseId(tokens[1]);
    const flag = parser.parseFlag(tokens[2]);
    if (pid === null || flag === null) {
      return "ERR ARG";
    }
    return mutations.mark(store, pid, flag);
  }
  if (cmd === "CONTACT") {
    if (tokens.length !== 3) {
      return "ERR SYNTAX";
    }
    const pid = parser.parseId(tokens[1]);
    const phone = parser.parsePhone(tokens[2]);
    if (pid === null || phone === null) {
      return "ERR ARG";
    }
    return mutations.contact(store, pid, phone);
  }
  if (cmd === "ROUTE") {
    if (tokens.length !== 3) {
      return "ERR SYNTAX";
    }
    const src = parser.parseId(tokens[1]);
    const dst = parser.parseId(tokens[2]);
    if (src === null || dst === null) {
      return "ERR ARG";
    }
    if (!store.hasPlace(src) || !store.hasPlace(dst)) {
      return "ERR NO_PLACE";
    }
    return query.route(store, src, dst);
  }
  if (cmd === "NEARBY") {
    if (tokens.length !== 3) {
      return "ERR SYNTAX";
    }
    const pid = parser.parseId(tokens[1]);
    const k = parser.parseInteger(tokens[2], 1, 1000);
    if (pid === null || k === null) {
      return "ERR ARG";
    }
    if (!store.hasPlace(pid)) {
      return "ERR NO_PLACE";
    }
    return query.nearby(store, pid, k);
  }
  if (cmd === "RANK") {
    if (tokens.length !== 2) {
      return "ERR SYNTAX";
    }
    const k = parser.parseInteger(tokens[1], 1, 1000);
    if (k === null) {
      return "ERR ARG";
    }
    return ranking.rank(store, k);
  }
  if (cmd === "STATS") {
    if (tokens.length !== 1) {
      return "ERR SYNTAX";
    }
    return analytics.stats(store);
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return "ERR SYNTAX";
    }
    return history.undo(store);
  }
  if (cmd === "QUIT") {
    return QUIT_SIGNAL;
  }
  return "ERR SYNTAX";
}

function run(text) {
  const store = new Store();
  const out = [];
  const lines = text.split("\n");
  for (const raw of lines) {
    const result = handle(store, raw);
    if (result === null) {
      continue;
    }
    if (result === QUIT_SIGNAL) {
      break;
    }
    out.push(result);
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const code = run(text);
  process.exitCode = code;
}

if (require.main === module) {
  main();
}

module.exports = { handle, run, QUIT_SIGNAL };
