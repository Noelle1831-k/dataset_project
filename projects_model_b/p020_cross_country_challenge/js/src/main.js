"use strict";

const fs = require("fs");
const { TERRAIN, renderVehicle } = require("./domain");
const { ERR, parseLine, parseIntBounded, checkArity } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { leaderboard, filterResults, bestByStage, scanRig } = require("./search");
const { summarize, renderStats } = require("./metrics");

const BOARD_MAX = 20;
const FILTER_MAX_TIME = 1000000;
const STOP_VERBS = ["EXIT", "QUIT"];
const FILTER_CLASSES = ["all", "buggy", "truck", "rally"];

function createSession() {
  // One CLI session: repository, journal and mutation engine.
  const repo = createRegistry();
  const journal = createJournal();
  const engine = createEngine(repo, journal);

  function state(line) {
    const arity = checkArity(line, 1);
    if (arity !== null) {
      return [arity];
    }
    const vid = line.args[0];
    const vehicle = repo.get(vid);
    if (vehicle === null) {
      return [ERR.NOT_FOUND];
    }
    const out = [renderVehicle(vehicle)];
    for (const stage of repo.rigStages(vid)) {
      out.push(`BEST stage=${stage} time=${repo.bestTime(vid, stage)}`);
    }
    const runs = scanRig(repo.allResults(), vid);
    const best = runs.length === 0 ? 0 : runs[0].time;
    out.push(`TOTAL races=${runs.length} best_time=${best}`);
    return out;
  }

  function board(line) {
    const arity = checkArity(line, 2);
    if (arity !== null) {
      return [arity];
    }
    const stage = line.args[0].toLowerCase();
    if (!TERRAIN[stage]) {
      return [ERR.ARG];
    }
    const limit = parseIntBounded(line.args[1], 1, BOARD_MAX);
    if (limit.error !== null) {
      return [limit.error];
    }
    const ranks = leaderboard(repo.allResults(), stage, limit.value);
    const out = [`BOARD stage=${stage} k=${limit.value}`];
    for (let i = 0; i < ranks.length; i += 1) {
      out.push(`RANK ${i + 1} vid=${ranks[i].vid} time=${ranks[i].time}`);
    }
    out.push(`BOARD END n=${ranks.length}`);
    return out;
  }

  function filter(line) {
    const arity = checkArity(line, 2);
    if (arity !== null) {
      return [arity];
    }
    const cls = line.args[0].toLowerCase();
    if (!FILTER_CLASSES.includes(cls)) {
      return [ERR.ARG];
    }
    const ceiling = parseIntBounded(line.args[1], 0, FILTER_MAX_TIME);
    if (ceiling.error !== null) {
      return [ceiling.error];
    }
    const hits = filterResults(repo.allResults(), repo.vehiclesMap(), cls, ceiling.value);
    const out = [`FILTER class=${cls} max_time=${ceiling.value}`];
    for (const record of hits) {
      out.push(`HIT vid=${record.vid} stage=${record.stage} time=${record.time}`);
    }
    out.push(`FILTER END n=${hits.length}`);
    return out;
  }

  function report(line) {
    const arity = checkArity(line, 0);
    if (arity !== null) {
      return [arity];
    }
    const summary = summarize(repo.allResults());
    if (summary === null) {
      return [ERR.EMPTY];
    }
    const out = [renderStats(summary, repo.size())];
    for (const record of bestByStage(repo.allResults())) {
      out.push(`BEST stage=${record.stage} vid=${record.vid} time=${record.time}`);
    }
    return out;
  }

  function dispatch(line) {
    const verb = line.verb;
    if (STOP_VERBS.includes(verb)) {
      return { lines: [], stop: true };
    }
    if (verb === "REGISTER") {
      return { lines: engine.register(line), stop: false };
    }
    if (verb === "TUNE") {
      return { lines: engine.tune(line), stop: false };
    }
    if (verb === "RUN") {
      return { lines: engine.run(line), stop: false };
    }
    if (verb === "ROLLBACK") {
      return { lines: engine.rollback(line), stop: false };
    }
    if (verb === "STATE") {
      return { lines: state(line), stop: false };
    }
    if (verb === "BOARD") {
      return { lines: board(line), stop: false };
    }
    if (verb === "FILTER") {
      return { lines: filter(line), stop: false };
    }
    if (verb === "REPORT") {
      return { lines: report(line), stop: false };
    }
    return { lines: [ERR.SYNTAX], stop: false };
  }

  return { dispatch, repo, journal };
}

function run() {
  // stdin -> stdout loop; blank lines and comments are skipped.
  const raw = fs.readFileSync(0, "utf8");
  const rows = raw.split("\n");
  const session = createSession();
  for (let i = 0; i < rows.length; i += 1) {
    const line = parseLine(rows[i]);
    if (line === null) {
      continue;
    }
    const outcome = session.dispatch(line);
    for (const text of outcome.lines) {
      process.stdout.write(text + "\n");
    }
    if (outcome.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { createSession, run };
