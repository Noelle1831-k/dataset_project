"use strict";
const fs = require("fs");
const { tokenize, parseInteger } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { parseFilter, renderFilter, leaderboard } = require("./search");
const { renderReport } = require("./metrics");
const { canonicalSite } = require("./domain");
function createCli() {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const operations = createOperations(registry, journal);
  function route(tokens) {
    const command = tokens[0].toUpperCase();
    const args = tokens.slice(1);
    if (command === "EXIT" || command === "QUIT") {
      return { lines: [], stop: true };
    }
    if (command === "REGISTER") return { result: operations.register(args), stop: false };
    if (command === "UPDATE") return { result: operations.update(args), stop: false };
    if (command === "REMOVE") return { result: operations.remove(args), stop: false };
    if (command === "ROLLBACK") return { result: operations.rollback(args), stop: false };
    if (command === "FILTER") {
      const options = parseFilter(args);
      if (options === null) return { result: { ok: false, lines: ["ERR BAD_FILTER"] }, stop: false };
      return { result: { ok: true, lines: renderFilter(registry.items(), options) }, stop: false };
    }
    if (command === "LEADERBOARD") {
      if (args.length > 1) return { result: { ok: false, lines: ["ERR BAD_ARG"] }, stop: false };
      const count = args.length === 0 ? 5 : parseInteger(args[0], 1, 50);
      if (count === null) return { result: { ok: false, lines: ["ERR BAD_ARG"] }, stop: false };
      return { result: { ok: true, lines: leaderboard(registry.items(), count) }, stop: false };
    }
    if (command === "REPORT") {
      if (args.length !== 0) return { result: { ok: false, lines: ["ERR BAD_ARG"] }, stop: false };
      return { result: { ok: true, lines: renderReport(registry.items()) }, stop: false };
    }
    if (command === "INSPECT") {
      if (args.length !== 1) return { result: { ok: false, lines: ["ERR BAD_ARG"] }, stop: false };
      const site = registry.get(args[0]);
      if (site === undefined) return { result: { ok: false, lines: ["ERR NOT_FOUND"] }, stop: false };
      return { result: { ok: true, lines: [canonicalSite(site)] }, stop: false };
    }
    return { result: { ok: false, lines: ["ERR UNKNOWN"] }, stop: false };
  }
  return { registry, journal, route };
}
function main() {
  const cli = createCli();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const event = cli.route(tokens);
    if (event.stop) {
      break;
    }
    if (event.result.lines.length > 0) {
      process.stdout.write(event.result.lines.join("\n") + "\n");
    }
  }
  return 0;
}
if (require.main === module) {
  process.exitCode = main();
}
module.exports = { createCli, main };
