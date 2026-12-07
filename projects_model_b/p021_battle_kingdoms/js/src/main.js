"use strict";

const fs = require("fs");
const { ArgError, tokenize, parseName, requireArgs, decodeInt } = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function inspect(registry, args) {
  requireArgs(args, 1);
  if (args[0].toUpperCase() === "ALL") {
    const lines = registry.all().map((kingdom) => metrics.formatState(kingdom));
    lines.push(`END INSPECT count=${registry.size()}`);
    return lines;
  }
  const kingdom = registry.lookup(parseName(args[0]));
  if (kingdom === undefined) throw new ArgError("NOT_FOUND");
  return [metrics.formatState(kingdom)];
}

function report(registry, journal, args) {
  if (args.length < 1) throw new ArgError("ARG_COUNT");
  const mode = args[0].toUpperCase();
  if (mode === "SUMMARY") {
    requireArgs(args, 1);
    return [metrics.formatSummary(registry, journal)];
  }
  if (mode === "LEADERBOARD") {
    requireArgs(args, 2);
    return search.leaderboardLines(registry.all(), decodeInt(args[1], 1, search.MAX_RANK));
  }
  if (mode === "FILTER") {
    requireArgs(args, 4);
    return search.filterLines(registry.all(), args.slice(1));
  }
  throw new ArgError("SYNTAX");
}

function route(tokens, registry, journal) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "EXIT" || command === "QUIT") {
    requireArgs(args, 0);
    return { lines: [], stop: true };
  }
  if (command === "INIT") return { lines: ops.initKingdom(registry, journal, args), stop: false };
  if (command === "BUILD") return { lines: ops.build(registry, journal, args), stop: false };
  if (command === "RECRUIT") return { lines: ops.recruit(registry, journal, args), stop: false };
  if (command === "RAID") return { lines: ops.raid(registry, journal, args), stop: false };
  if (command === "ROLLBACK") return { lines: ops.rollback(registry, journal, args), stop: false };
  if (command === "INSPECT") return { lines: inspect(registry, args), stop: false };
  if (command === "REPORT") return { lines: report(registry, journal, args), stop: false };
  throw new ArgError("CMD");
}

function run(text, sink) {
  const registry = createRegistry();
  const journal = createJournal();
  for (const raw of text.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) continue;
    let result;
    try {
      result = route(tokens, registry, journal);
    } catch (error) {
      const code = error instanceof ArgError ? error.code : "INTERNAL";
      sink(`ERR ${code}\n`);
      continue;
    }
    for (const line of result.lines) sink(`${line}\n`);
    if (result.stop) break;
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input, (line) => process.stdout.write(line));
}

if (require.main === module) process.exit(main());
module.exports = { inspect, report, route, run, main };
