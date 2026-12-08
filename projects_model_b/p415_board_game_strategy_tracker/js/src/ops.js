"use strict";
const { parseAction, parseArchetype, parseFilterArgs, parseIdent,
  parseIntStrict } = require("./lexer");
const { applyMove, createStrategy, grade, restore, snapshot } = require("./domain");
const { filterStrategies } = require("./search");
const { evaluateMetrics } = require("./metrics");

class OpError extends Error {
  constructor(code) { super(code); this.code = code; }
}

function createOps(registry, journal) {
  function handleInit(args) {
    if (args.length !== 4) throw new OpError("SYNTAX");
    const ident = parseIdent(args[0]);
    const archetype = parseArchetype(args[1]);
    const risk = parseIntStrict(args[2], 0, 100);
    const focus = parseIntStrict(args[3], 0, 100);
    if (registry.has(ident)) throw new OpError("EXISTS");
    const strategy = createStrategy(ident, archetype, risk, focus);
    registry.add(strategy);
    journal.reset(ident, snapshot(strategy));
    return [`OK INIT ${ident} archetype=${archetype} risk=${risk} focus=${focus}`];
  }
  function handleMove(args) {
    if (args.length !== 4) throw new OpError("SYNTAX");
    const ident = parseIdent(args[0]);
    const action = parseAction(args[1]);
    const tile = parseIntStrict(args[2], 0, 63);
    const value = parseIntStrict(args[3], 0, 50);
    const strategy = registry.get(ident);
    if (strategy === undefined) throw new OpError("NOTFOUND");
    applyMove(strategy, action, tile, value);
    journal.record(ident, snapshot(strategy));
    return [`OK MOVE ${ident} turn=${strategy.moves} score=${strategy.score} risk=${strategy.risk} focus=${strategy.focus}`];
  }
  function handleUndo(args) {
    if (args.length !== 2) throw new OpError("SYNTAX");
    const ident = parseIdent(args[0]);
    const count = parseIntStrict(args[1], 1, 10000);
    const strategy = registry.get(ident);
    if (strategy === undefined) throw new OpError("NOTFOUND");
    if (strategy.moves === 0) throw new OpError("EMPTY");
    if (count > strategy.moves) throw new OpError("RANGE");
    restore(strategy, journal.undo(ident, count));
    return [`OK UNDO ${ident} removed=${count} moves=${strategy.moves} score=${strategy.score}`];
  }
  function handleEval(args) {
    if (args.length !== 1) throw new OpError("SYNTAX");
    const strategy = registry.get(parseIdent(args[0]));
    if (strategy === undefined) throw new OpError("NOTFOUND");
    return [`EVAL ${strategy.ident} archetype=${strategy.archetype} moves=${strategy.moves} score=${strategy.score} risk=${strategy.risk} focus=${strategy.focus} grade=${grade(strategy.score)}`];
  }
  function handleFilter(args) {
    const spec = parseFilterArgs(args);
    const rows = filterStrategies(registry.values(), spec);
    const lines = [`FILTER count=${rows.length}`];
    for (const strategy of rows) {
      lines.push(`ROW id=${strategy.ident} archetype=${strategy.archetype} score=${strategy.score} moves=${strategy.moves}`);
    }
    return lines;
  }
  function handleReport(args) {
    if (args.length !== 0) throw new OpError("SYNTAX");
    return evaluateMetrics(registry);
  }
  return { handleInit, handleMove, handleUndo, handleEval, handleFilter, handleReport };
}

module.exports = { OpError, createOps };
