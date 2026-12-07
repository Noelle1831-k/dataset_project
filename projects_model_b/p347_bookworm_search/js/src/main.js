"use strict";

const fs = require("fs");
const { FIELD_KEYS, LexError, parseInteger, parsePairs, splitCommand, splitPipe, validId } = require("./lexer");
const { createBook } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOps } = require("./ops");
const { runSearch, runLeaderboard } = require("./search");
const { renderReport, selectPopulation } = require("./metrics");

const STOP_VERBS = ["EXIT", "QUIT"];

function createEngine() {
  const repo = createRegistry();
  const journal = createJournal();
  const ops = createOps(repo, journal);

  function doUpdate(tail) {
    const tokens = tail.split(/\s+/).filter(Boolean);
    if (tokens.length < 2) throw new LexError("SYNTAX", "update arity");
    const bid = tokens[0];
    if (!validId(bid)) throw new LexError("BAD_ARG", "id");
    const patch = parsePairs(tokens.slice(1), FIELD_KEYS);
    return ops.update(bid, patch);
  }

  function doRemove(tail) {
    const tokens = tail.split(/\s+/).filter(Boolean);
    if (tokens.length !== 1 || !validId(tokens[0])) throw new LexError("BAD_ARG", "id");
    return ops.remove(tokens[0]);
  }

  function doRollback(tail) {
    const pairs = parsePairs(tail.split(/\s+/).filter(Boolean), ["n"]);
    if (pairs.n === undefined) throw new LexError("BAD_ARG", "n");
    const steps = parseInteger(pairs.n, 1, 10000, "n");
    const outcome = ops.rollback(steps);
    return ["OK " + outcome.applied].concat(outcome.lines);
  }

  function dispatch(verb, tail) {
    if (STOP_VERBS.includes(verb)) {
      if (tail.trim()) throw new LexError("SYNTAX", "exit takes no argument");
      return { lines: [], stop: true };
    }
    if (verb === "REGISTER") return { lines: [ops.register(createBook(splitPipe(tail)))], stop: false };
    if (verb === "UPDATE") return { lines: [doUpdate(tail)], stop: false };
    if (verb === "REMOVE") return { lines: [doRemove(tail)], stop: false };
    if (verb === "SEARCH") return { lines: runSearch(repo, tail.split(/\s+/).filter(Boolean)), stop: false };
    if (verb === "LEADERBOARD") return { lines: runLeaderboard(repo, tail.split(/\s+/).filter(Boolean)), stop: false };
    if (verb === "REPORT") {
      const population = selectPopulation(repo.allBooks(), tail.split(/\s+/).filter(Boolean));
      return { lines: renderReport(population), stop: false };
    }
    if (verb === "ROLLBACK") return { lines: doRollback(tail), stop: false };
    throw new LexError("UNKNOWN_CMD", verb);
  }

  function handle(line) {
    try {
      const parsed = splitCommand(line);
      const outcome = dispatch(parsed.verb, parsed.tail);
      return { ok: true, lines: outcome.lines, stop: outcome.stop };
    } catch (err) {
      if (err instanceof LexError) return { ok: false, code: err.code, lines: [], stop: false };
      return { ok: false, code: "SYNTAX", lines: [], stop: false };
    }
  }

  return { handle };
}

function runStream(text) {
  const engine = createEngine();
  const out = [];
  const lines = text.split("\n");
  for (const raw of lines) {
    if (!raw.trim()) continue;
    const result = engine.handle(raw);
    if (result.ok) {
      for (const line of result.lines) out.push(line);
      if (result.stop) break;
    } else {
      out.push("ERR " + result.code);
    }
  }
  if (out.length > 0) process.stdout.write(out.join("\n") + "\n");
}

if (require.main === module) {
  runStream(fs.readFileSync(0, "utf8"));
}

module.exports = { createEngine, runStream };
