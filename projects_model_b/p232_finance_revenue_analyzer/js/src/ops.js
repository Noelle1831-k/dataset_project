"use strict";

const { CliError, checkArgs, decodeInt } = require("./lexer");
const { CATEGORIES, MAX_MONEY, buildSource, attainmentBps } = require("./domain");
const { createJournal } = require("./journal");
const { filterSources } = require("./search");
const { renderFilter, renderReport } = require("./metrics");

function createEngine(registry) {
  const journal = createJournal();

  function mustGet(sourceId) {
    const found = registry.get(sourceId);
    if (found === undefined) throw new CliError("NOT_FOUND");
    return found;
  }

  function register(args) {
    checkArgs(args, ["id", "name", "category", "target"], ["id", "name", "category", "target"]);
    const target = decodeInt(args.target, 0, MAX_MONEY);
    let source;
    try {
      source = buildSource(args.id, args.name, args.category, target);
    } catch (error) {
      throw new CliError("ARG");
    }
    if (registry.get(source.sourceId) !== undefined) throw new CliError("DUPLICATE");
    journal.remember(registry, "REGISTER");
    registry.add(source);
    return [`OK REGISTER ${source.sourceId}`];
  }

  function book(args) {
    checkArgs(args, ["id", "amount"], ["id", "amount"]);
    const amount = decodeInt(args.amount, 1, MAX_MONEY);
    const source = mustGet(args.id);
    journal.remember(registry, "BOOK");
    source.revenue += amount;
    return [`OK BOOK ${source.sourceId} ${source.revenue}`];
  }

  function adjust(args) {
    checkArgs(args, ["id", "delta"], ["id", "delta"]);
    const delta = decodeInt(args.delta, -MAX_MONEY, MAX_MONEY);
    const source = mustGet(args.id);
    const next = source.revenue + delta;
    if (next < 0) throw new CliError("STATE");
    journal.remember(registry, "ADJUST");
    source.revenue = next;
    return [`OK ADJUST ${source.sourceId} ${source.revenue}`];
  }

  function remove(args) {
    checkArgs(args, ["id"], ["id"]);
    const source = mustGet(args.id);
    journal.remember(registry, "REMOVE");
    registry.remove(source.sourceId);
    return [`OK REMOVE ${source.sourceId}`];
  }

  function filter(args) {
    checkArgs(args, ["category", "min", "max"]);
    const category = args.category;
    if (category !== undefined && !CATEGORIES.includes(category)) throw new CliError("ARG");
    const low = "min" in args ? decodeInt(args.min, 0, MAX_MONEY * 1000) : 0;
    const high = "max" in args ? decodeInt(args.max, 0, MAX_MONEY * 1000) : MAX_MONEY * 1000;
    if (low > high) throw new CliError("RANGE");
    return renderFilter(filterSources(registry.values(), category, low, high));
  }

  function rollback(args) {
    checkArgs(args, []);
    const remaining = journal.rollback(registry);
    if (remaining === null) throw new CliError("EMPTY");
    return [`OK ROLLBACK ${remaining}`];
  }

  function execute(command, args) {
    const handlers = {
      REGISTER: register, BOOK: book, ADJUST: adjust, REMOVE: remove,
      FILTER: filter, REPORT: (values) => renderReport(registry.values()),
      ROLLBACK: rollback,
    };
    if (!(command in handlers)) throw new CliError("SYNTAX");
    if (command === "REPORT") checkArgs(args, []);
    return handlers[command](args);
  }

  return { execute };
}

module.exports = { createEngine };
