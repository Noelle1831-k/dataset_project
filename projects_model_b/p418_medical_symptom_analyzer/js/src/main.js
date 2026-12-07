"use strict";

const fs = require("fs");
const { tokenize, SYM_RE, decodeBound, decodeSymptoms } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { SORT_ORDERS, analyze, filterConditions } = require("./search");
const { buildReport } = require("./metrics");

function createSession() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  return { registry, journal, operations };
}

function handleFilter(session, args) {
  if (args.length !== 4) return ["ERR SYNTAX"];
  const low = decodeBound(args[0], 0, 100);
  const high = decodeBound(args[1], 0, 100);
  if (low === null || high === null) return ["ERR VALUE"];
  if (low > high) return ["ERR BAD_RANGE"];
  const symptom = args[2];
  if (symptom !== "*" && !SYM_RE.test(symptom)) return ["ERR SYNTAX"];
  const order = args[3];
  if (!SORT_ORDERS.includes(order)) return ["ERR BAD_ARG"];
  return filterConditions(session.registry, low, high, symptom, order);
}

function handleAnalyze(session, args) {
  if (args.length !== 1) return ["ERR SYNTAX"];
  const symptoms = decodeSymptoms(args[0]);
  if (symptoms === null) return ["ERR SYNTAX"];
  return analyze(session.registry, new Set(symptoms));
}

function handleCommand(session, tokens) {
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (verb === "EXIT" || verb === "QUIT") return { lines: [], stop: true };
  if (verb === "REGISTER") return { lines: session.operations.register(args), stop: false };
  if (verb === "UPDATE") return { lines: session.operations.update(args), stop: false };
  if (verb === "REMOVE") return { lines: session.operations.remove(args), stop: false };
  if (verb === "ANALYZE") return { lines: handleAnalyze(session, args), stop: false };
  if (verb === "FILTER") return { lines: handleFilter(session, args), stop: false };
  if (verb === "ROLLBACK") return { lines: session.operations.rollback(args), stop: false };
  if (verb === "REPORT") {
    if (args.length > 0) return { lines: ["ERR SYNTAX"], stop: false };
    return { lines: buildReport(session.registry), stop: false };
  }
  return { lines: ["ERR UNKNOWN_CMD"], stop: false };
}

function renderLines(lines) {
  if (lines.length === 0) return "";
  return lines.join("\n") + "\n";
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const session = createSession();
  const rows = text.split("\n");
  let index = 0;
  let stop = false;
  while (index < rows.length && !stop) {
    const tokens = tokenize(rows[index]);
    index += 1;
    if (tokens.length === 0) continue;
    const result = handleCommand(session, tokens);
    process.stdout.write(renderLines(result.lines));
    stop = result.stop;
  }
}

run();
