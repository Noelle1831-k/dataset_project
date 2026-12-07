"use strict";

const fs = require("fs");
const { ProtocolError, fail, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterConcepts, leaderboard } = require("./search");
const {
  buildReport, formatConcept, formatReport,
} = require("./metrics");

function dispatch(tokens, engine) {
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) fail("ARGS");
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    const concept = engine.register(tokens);
    return {
      lines: [`OK REGISTER id=${concept.conceptId} score=${concept.score}`],
      stop: false,
    };
  }
  if (command === "UPDATE") {
    const concept = engine.update(tokens);
    return {
      lines: [`OK UPDATE id=${concept.conceptId} score=${concept.score}`],
      stop: false,
    };
  }
  if (command === "REMOVE") {
    const concept = engine.remove(tokens);
    return { lines: [`OK REMOVE id=${concept.conceptId}`], stop: false };
  }
  if (command === "ROLLBACK") {
    const reverted = engine.rollback(tokens);
    return { lines: [`OK ROLLBACK reverted=${reverted}`], stop: false };
  }
  if (command === "FILTER") {
    const result = filterConcepts(engine.registry, tokens.slice(1));
    const lines = [`RESULT total=${result.total} shown=${result.visible.length}`];
    result.visible.forEach((item) => lines.push(formatConcept(item)));
    return { lines, stop: false };
  }
  if (command === "LEADERBOARD") {
    const rows = leaderboard(engine.registry, tokens);
    const lines = [`RESULT count=${rows.length}`];
    rows.forEach((item, index) => {
      lines.push(`RANK ${index + 1} ${item.conceptId} ${item.score}`);
    });
    return { lines, stop: false };
  }
  if (command === "REPORT") {
    if (tokens.length !== 1) fail("ARGS");
    return { lines: [formatReport(buildReport(engine.registry))], stop: false };
  }
  fail("COMMAND");
}

function processLine(raw, engine) {
  const tokens = tokenize(raw);
  if (tokens.length === 0) return { lines: [], stop: false };
  try {
    return dispatch(tokens, engine);
  } catch (error) {
    const code = error instanceof ProtocolError || typeof error.code === "string"
      ? error.code : "INTERNAL";
    return { lines: [`ERR ${code}`], stop: false };
  }
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createOperationEngine(createRegistry(), createJournal());
  for (const raw of input.split(/\r?\n/)) {
    const result = processLine(raw, engine);
    result.lines.forEach((line) => console.log(line));
    if (result.stop) break;
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { dispatch, processLine, run };
