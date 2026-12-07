"use strict";

const fs = require("fs");
const metrics = require("./metrics");
const ops = require("./ops");
const search = require("./search");
const lexer = require("./lexer");
const registryModule = require("./registry");
const journalModule = require("./journal");

const STOP_WORDS = ["EXIT", "QUIT"];

function buildTable() {
  return {
    REGISTER: ops.opRegister,
    UPDATE: ops.opUpdate,
    REMOVE: ops.opRemove,
    RATE: ops.opRate,
    ROLLBACK: ops.opRollback,
    FILTER: search.handleFilter,
    REPORT: metrics.handleReport,
  };
}

function dispatch(table, reg, jrn, tok) {
  const handler = table[tok.cmd];
  if (handler === undefined) return ["ERR SYNTAX unknown command " + tok.cmd];
  if (tok.err !== "") return ["ERR " + tok.err + " duplicate field"];
  try {
    return handler(reg, jrn, tok);
  } catch (error) {
    return ["ERR INTERNAL engine failure"];
  }
}

function emit(lines) {
  const parts = [];
  for (let index = 0; index < lines.length; index += 1) parts.push(lines[index] + "\n");
  return parts.join("");
}

function runStream(text) {
  const reg = registryModule.createRegistry();
  const jrn = journalModule.createJournal();
  const table = buildTable();
  const raw = text.split("\n");
  let output = "";
  for (let index = 0; index < raw.length; index += 1) {
    const line = raw[index].trim();
    if (line.length === 0) continue;
    const tok = lexer.tokenize(line);
    if (STOP_WORDS.indexOf(tok.cmd) >= 0) break;
    output += emit(dispatch(table, reg, jrn, tok));
  }
  return output;
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (error) {
    text = "";
  }
  process.stdout.write(runStream(text));
  return 0;
}

main();
