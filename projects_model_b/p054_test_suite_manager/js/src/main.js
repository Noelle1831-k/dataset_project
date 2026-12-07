"use strict";

const fs = require("fs");
const domain = require("./domain");
const journalModule = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registryModule = require("./registry");
const search = require("./search");

function buildEngine() {
  return ops.createEngine(registryModule.createRegistry(), journalModule.createJournal());
}

function handle(engine, line) {
  const tokens = lexer.splitWords(line);
  if (tokens.length === 0) {
    return { ok: true, lines: [], stop: false };
  }
  const command = lexer.decodeCommand(tokens[0]);
  if (command === "EXIT" || command === "QUIT") {
    return { ok: true, lines: [], stop: true };
  }
  if (command === "CREATE") {
    return { ok: true, lines: engine.create(tokens.slice(1)), stop: false };
  }
  if (command === "UPDATE") {
    return { ok: true, lines: engine.update(tokens.slice(1)), stop: false };
  }
  if (command === "REMOVE") {
    return { ok: true, lines: engine.remove(tokens.slice(1)), stop: false };
  }
  if (command === "ROLLBACK") {
    return { ok: true, lines: engine.rollback(tokens.slice(1)), stop: false };
  }
  if (command === "RUN") {
    if (tokens.length !== 2) {
      return { ok: false, lines: ["ERR SYNTAX"], stop: false };
    }
    const cases = engine.registry.suiteCases(tokens[1]);
    if (cases.length === 0) {
      return { ok: false, lines: ["ERR EMPTY"], stop: false };
    }
    const plan = search.runPlan(cases);
    const lines = [];
    let start = 0;
    plan.forEach((item, index) => {
      const end = start + item.durationMs;
      lines.push(`RUN ${index + 1} ${item.id} p=${item.priority} start=${start} end=${end} ` +
        `status=${item.status} score=${domain.caseScore(item)}`);
      start = end;
    });
    lines.push(metrics.formatSummary(tokens[1], plan));
    return { ok: true, lines, stop: false };
  }
  if (command === "FILTER") {
    const criteria = search.parseFilters(tokens.slice(1));
    const hits = search.filterCases(engine.registry, criteria);
    const lines = hits.map((item) => `CASE ${item.id} ${item.suite} p=${item.priority} ` +
      `${item.status} ${item.durationMs} ${domain.caseScore(item)}`);
    lines.push(`COUNT ${hits.length}`);
    return { ok: true, lines, stop: false };
  }
  if (command === "REPORT") {
    if (tokens.length !== 1) {
      return { ok: false, lines: ["ERR SYNTAX"], stop: false };
    }
    return { ok: true, lines: metrics.formatReport(engine.registry, search.suiteRanking(engine.registry)), stop: false };
  }
  return { ok: false, lines: [`ERR UNKNOWN ${tokens[0]}`], stop: false };
}

function execute(engine, line) {
  try {
    return handle(engine, line);
  } catch (failure) {
    if (failure instanceof lexer.LexError || failure instanceof ops.OpsError) {
      return { ok: false, lines: [`ERR ${failure.code}`], stop: false };
    }
    throw failure;
  }
}

function main() {
  const engine = buildEngine();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  let index = 0;
  while (index < lines.length) {
    const result = execute(engine, lines[index]);
    index += 1;
    if (result.lines.length > 0) {
      process.stdout.write(result.lines.join("\n") + "\n");
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

process.exitCode = main();
