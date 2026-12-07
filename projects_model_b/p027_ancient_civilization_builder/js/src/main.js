"use strict";

const fs = require("fs");

const {
  DomainError,
  MAX_LEVEL,
  STRUCT_TYPES,
  eraName,
  newState,
} = require("./domain");
const { JournalError, createJournal } = require("./journal");
const {
  LexError,
  parseChoice,
  parseIdent,
  parseInteger,
  parseLine,
  tokenize,
} = require("./lexer");
const { renderReport } = require("./metrics");
const { createEngine, resourceTail } = require("./ops");
const { createRegistry } = require("./registry");
const { ORDERS, SORT_KEYS, filterItems, renderRow, sortItems, takeTop } = require("./search");

const ALLOWED = {
  INIT: ["era", "food", "wood", "stone", "gold"],
  BUILD: ["id", "type"],
  UPGRADE: ["id"],
  DEMOLISH: ["id"],
  TICK: ["n"],
  ROLLBACK: ["n"],
  QUERY: ["type", "min_level", "sort", "order", "k", "mode"],
};
const REQUIRED = {
  INIT: [],
  BUILD: ["id", "type"],
  UPGRADE: ["id"],
  DEMOLISH: ["id"],
  TICK: [],
  ROLLBACK: [],
  QUERY: [],
};
const RES_DEFAULTS = { food: 120, wood: 80, stone: 60, gold: 40 };
const RES_CAP = 1000000000;

function createCli() {
  let state = null;
  let registry = createRegistry();
  const journal = createJournal();
  let engine = null;

  function requireState() {
    if (state === null) {
      throw new DomainError("NOT_INIT");
    }
  }

  function mutate(label, action) {
    requireState();
    journal.record(label, state, registry.all());
    try {
      return action();
    } catch (err) {
      journal.dropLast();
      throw err;
    }
  }

  function cmdInit(fields) {
    const era = parseInteger(fields.era === undefined ? "1" : fields.era, 1, 3);
    const res = {};
    for (const key of Object.keys(RES_DEFAULTS)) {
      res[key] = parseInteger(
        fields[key] === undefined ? String(RES_DEFAULTS[key]) : fields[key],
        0,
        RES_CAP
      );
    }
    state = newState(era, res);
    registry = createRegistry();
    journal.clear();
    engine = createEngine(state, registry);
    return ["INIT turn=0 era=" + eraName(era) + " " + resourceTail(state)];
  }

  function cmdBuild(fields) {
    const id = parseIdent(fields.id);
    parseChoice(fields.type, STRUCT_TYPES);
    return [mutate("build:" + id, () => engine.build(id, fields.type))];
  }

  function cmdUpgrade(fields) {
    const id = parseIdent(fields.id);
    return [mutate("upgrade:" + id, () => engine.upgrade(id))];
  }

  function cmdDemolish(fields) {
    const id = parseIdent(fields.id);
    return [mutate("demolish:" + id, () => engine.demolish(id))];
  }

  function cmdTick(fields) {
    const turns = parseInteger(fields.n === undefined ? "1" : fields.n, 1, 200);
    return mutate("tick:" + turns, () => engine.tick(turns));
  }

  function cmdRollback(fields) {
    const count = parseInteger(fields.n === undefined ? "1" : fields.n, 1, 64);
    requireState();
    const restored = journal.rollback(count);
    state = restored.state;
    registry.replace(restored.items);
    engine = createEngine(state, registry);
    return [
      "ROLLBACK restored=" + count +
      " label=" + restored.label +
      " turn=" + state.turn +
      " structures=" + restored.items.length,
    ];
  }

  function cmdQuery(fields) {
    requireState();
    const mode = fields.mode === undefined ? "list" : fields.mode;
    if (mode === "report") {
      return renderReport(state, registry.all());
    }
    if (mode !== "list") {
      throw new DomainError("ARG", mode);
    }
    let type = null;
    if (fields.type !== undefined) {
      parseChoice(fields.type, STRUCT_TYPES);
      type = fields.type;
    }
    const minLevel = fields.min_level === undefined
      ? null
      : parseInteger(fields.min_level, 1, MAX_LEVEL);
    const sortKey = fields.sort === undefined ? "id" : fields.sort;
    parseChoice(sortKey, SORT_KEYS);
    const order = fields.order === undefined ? "asc" : fields.order;
    parseChoice(order, ORDERS);
    const k = fields.k === undefined ? 0 : parseInteger(fields.k, 1, 64);
    let items = filterItems(registry.all(), type, minLevel);
    items = sortItems(items, sortKey, order, state.era);
    items = takeTop(items, k);
    const lines = ["QUERY count=" + items.length + " total=" + registry.count()];
    for (const st of items) {
      lines.push(renderRow(st, state.era));
    }
    return lines;
  }

  const routes = {
    INIT: cmdInit,
    BUILD: cmdBuild,
    UPGRADE: cmdUpgrade,
    DEMOLISH: cmdDemolish,
    TICK: cmdTick,
    ROLLBACK: cmdRollback,
    QUERY: cmdQuery,
  };

  function handleLine(raw) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      return { lines: [], stop: false };
    }
    const verb = tokens[0].toUpperCase();
    if (verb === "EXIT" || verb === "QUIT") {
      return { lines: [], stop: true };
    }
    if (!Object.prototype.hasOwnProperty.call(ALLOWED, verb)) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    try {
      const parsed = parseLine(raw, ALLOWED[verb], REQUIRED[verb]);
      return { lines: routes[verb](parsed.fields), stop: false };
    } catch (err) {
      if (err instanceof LexError || err instanceof DomainError || err instanceof JournalError) {
        return { lines: ["ERR " + err.code], stop: false };
      }
      return { lines: ["ERR INTERNAL"], stop: false };
    }
  }

  return { handleLine };
}

function main() {
  const cli = createCli();
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split("\n");
  const out = [];
  for (const raw of rows) {
    const result = cli.handleLine(raw);
    for (const line of result.lines) {
      out.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
