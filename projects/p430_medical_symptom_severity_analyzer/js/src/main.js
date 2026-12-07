"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

function formatRows(rows) {
  const lines = [];
  for (let index = 0; index < rows.length; index += 1) {
    const rec = rows[index];
    lines.push(
      "ROW " + rec.id + " " + rec.sym + " " + rec.day + " " +
      rec.severity + " " + rec.duration
    );
  }
  lines.push("COUNT " + rows.length);
  return lines;
}

function handle(tokens, store, history) {
  const cmd = tokens[0];
  const size = tokens.length;
  if (cmd === "LOG") {
    if (size !== 5) {
      return ["ERR SYNTAX"];
    }
    const sym = tokens[1];
    const day = parser.parseInteger(tokens[2]);
    const severity = parser.parseInteger(tokens[3]);
    const duration = parser.parseInteger(tokens[4]);
    if (day === null || severity === null || duration === null) {
      return ["ERR SYNTAX"];
    }
    const outcome = mutations.createRecord(store, sym, day, severity, duration);
    if (outcome.err !== null) {
      return ["ERR " + outcome.err];
    }
    history.record(outcome.action);
    return ["OK LOG " + outcome.action.rec.id];
  }
  if (cmd === "UPDATE") {
    if (size !== 4) {
      return ["ERR SYNTAX"];
    }
    const recordId = parser.parseInteger(tokens[1]);
    const severity = parser.parseInteger(tokens[2]);
    const duration = parser.parseInteger(tokens[3]);
    if (recordId === null || severity === null || duration === null) {
      return ["ERR SYNTAX"];
    }
    const outcome = mutations.updateRecord(store, recordId, severity, duration);
    if (outcome.err !== null) {
      return ["ERR " + outcome.err];
    }
    history.record(outcome.action);
    return ["OK UPDATE " + recordId];
  }
  if (cmd === "DELETE") {
    if (size !== 2) {
      return ["ERR SYNTAX"];
    }
    const recordId = parser.parseInteger(tokens[1]);
    if (recordId === null) {
      return ["ERR SYNTAX"];
    }
    const outcome = mutations.deleteRecord(store, recordId);
    if (outcome.err !== null) {
      return ["ERR " + outcome.err];
    }
    history.record(outcome.action);
    return ["OK DELETE " + recordId];
  }
  if (cmd === "UNDO") {
    if (size !== 1) {
      return ["ERR SYNTAX"];
    }
    const outcome = history.undo(store);
    if (outcome.err !== null) {
      return ["ERR " + outcome.err];
    }
    return ["OK UNDO " + outcome.result.kind + " " + outcome.result.id];
  }
  if (cmd === "LIST") {
    if (size !== 4) {
      return ["ERR SYNTAX"];
    }
    const sym = tokens[1];
    const start = parser.parseInteger(tokens[2]);
    const end = parser.parseInteger(tokens[3]);
    if (start === null || end === null) {
      return ["ERR SYNTAX"];
    }
    if (sym !== "*" && !parser.isSym(sym)) {
      return ["ERR SYM"];
    }
    if (start < 1 || end > 10000 || start > end) {
      return ["ERR RANGE"];
    }
    return formatRows(query.filterRange(store, sym, start, end));
  }
  if (cmd === "RANK") {
    if (size !== 2 && size !== 3) {
      return ["ERR SYNTAX"];
    }
    const limit = parser.parseInteger(tokens[1]);
    if (limit === null) {
      return ["ERR SYNTAX"];
    }
    if (limit < 1 || limit > 1000) {
      return ["ERR ARG"];
    }
    const sym = size === 3 ? tokens[2] : "*";
    if (sym !== "*" && !parser.isSym(sym)) {
      return ["ERR SYM"];
    }
    const rows = ranking.rankRecords(store, limit, sym);
    const lines = [];
    for (let index = 0; index < rows.length; index += 1) {
      const rec = rows[index];
      lines.push(
        "RANK " + (index + 1) + " " + rec.id + " " + rec.sym + " " +
        rec.day + " " + rec.severity + " " + rec.duration
      );
    }
    lines.push("COUNT " + rows.length);
    return lines;
  }
  if (cmd === "STATS") {
    if (size !== 2) {
      return ["ERR SYNTAX"];
    }
    const sym = tokens[1];
    if (sym !== "*" && !parser.isSym(sym)) {
      return ["ERR SYM"];
    }
    return [analytics.computeStats(store, sym)];
  }
  return ["ERR SYNTAX"];
}

function main() {
  const store = new storeModule.Store();
  const history = new historyModule.History();
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  const output = [];
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = parser.tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT" || tokens[0] === "EOF") {
      if (tokens.length === 1) {
        break;
      }
      output.push("ERR SYNTAX");
      continue;
    }
    const produced = handle(tokens, store, history);
    for (let pos = 0; pos < produced.length; pos += 1) {
      output.push(produced[pos]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { formatRows, handle, main };
