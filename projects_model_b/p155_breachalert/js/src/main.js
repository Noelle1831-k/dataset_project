"use strict";
// Command router and stdin/stdout protocol loop.
const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const domain = require("./domain");
const { createOperations } = require("./ops");

function handleCommand(engine, parts) {
  const command = parts[0];
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  if (command === "REGISTER") {
    const result = engine.register(parts);
    if (result.error !== undefined) return { lines: ["ERR " + result.error] };
    const f = result.finding;
    return { lines: [`OK REGISTER id=${f.ident} score=${f.score} status=${f.status} alert=${f.alert}`] };
  }
  if (command === "UPDATE") {
    const result = engine.update(parts);
    if (result.error !== undefined) return { lines: ["ERR " + result.error] };
    const f = result.finding;
    return { lines: [`OK UPDATE id=${f.ident} score=${f.score} status=${f.status} alert=${f.alert}`] };
  }
  if (command === "REMOVE") {
    const result = engine.remove(parts);
    if (result.error !== undefined) return { lines: ["ERR " + result.error] };
    return { lines: ["OK REMOVE id=" + result.finding.ident] };
  }
  if (command === "ROLLBACK") {
    const result = engine.rollback(parts);
    if (result.error !== undefined) return { lines: ["ERR " + result.error] };
    return { lines: [`OK ROLLBACK steps=${result.steps} total=${engine.journal.length()}`] };
  }
  if (command === "FILTER") {
    const parsed = search.parseFilters(parts.slice(1));
    if (parsed.error !== undefined) return { lines: ["ERR " + parsed.error] };
    const rows = search.filterFindings(engine.registry, parsed.predicates);
    const lines = ["RESULT count=" + rows.length];
    rows.forEach(function append(row) { lines.push(metrics.findingRow(row)); });
    return { lines };
  }
  if (command === "LEADERBOARD") {
    if (parts.length > 2) return { lines: ["ERR SYNTAX"] };
    let top = 5;
    if (parts.length === 2) {
      const parsed = lexer.parseIntStrict(parts[1]);
      if (parsed === undefined || parsed < 1 || parsed > 100) return { lines: ["ERR ARG"] };
      top = parsed;
    }
    const ranked = search.leaderboard(engine.registry, top);
    const lines = ["BOARD count=" + ranked.length];
    ranked.forEach(function append(finding, index) {
      lines.push(`RANK pos=${index + 1} id=${finding.ident} score=${finding.score} severity=${finding.severity}`);
    });
    return { lines };
  }
  if (command === "REPORT") {
    if (parts.length !== 1) return { lines: ["ERR SYNTAX"] };
    return { lines: metrics.reportLines(engine.registry) };
  }
  return { lines: ["ERR COMMAND"] };
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const engine = createOperations();
  const inputLines = text.split(/\r?\n/);
  let stop = false;
  for (let i = 0; i < inputLines.length && !stop; i += 1) {
    const parts = lexer.tokenize(inputLines[i]);
    if (parts.length === 0) continue;
    const result = handleCommand(engine, parts);
    if (result.lines.length > 0) process.stdout.write(result.lines.join("\n") + "\n");
    stop = result.stop === true;
  }
  return 0;
}

if (require.main === module) process.exit(main());
module.exports = { handleCommand, main };
