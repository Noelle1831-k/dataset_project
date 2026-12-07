"use strict";

const fs = require("fs");
const { DomainError } = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const { createEngine } = require("./ops");
const search = require("./search");

const engine = createEngine();
const stateCommands = new Set(["STOCK", "TICK", "FILTER", "ROLLBACK", "REPORT"]);

function handleFilter(args) {
  lexer.validateKeys(args, [], ["min_price", "max_price", "sort", "order", "limit"]);
  const minimum = lexer.decodeOptionalInt(args, "min_price", 0, 0, 100000);
  const maximum = lexer.decodeOptionalInt(args, "max_price", 100000, 0, 100000);
  if (minimum > maximum) throw new DomainError("RANGE");
  const sortKey = lexer.decodeChoice(args, "sort", new Set(["price", "stock", "sold", "sku"]), "sku");
  const order = lexer.decodeChoice(args, "order", new Set(["asc", "desc"]), "asc");
  const limit = lexer.decodeOptionalInt(args, "limit", 10, 1, 50);
  const result = search.scanCatalog(engine.registry.products(), engine.state.soldBySku, minimum, maximum, sortKey, order, limit);
  return { lines: metrics.renderFilter(result.rows, result.count), stop: false };
}

function dispatch(command) {
  const { name, args } = command;
  if (name === "EXIT") {
    lexer.validateKeys(args, [], []);
    return { lines: ["BYE"], stop: true };
  }
  if (name === "INIT") {
    lexer.validateKeys(args, ["cash", "capacity", "staff"], []);
    const cash = lexer.decodeInt(args, "cash", 0, 1000000000);
    const capacity = lexer.decodeInt(args, "capacity", 1, 100000);
    const staff = lexer.decodeInt(args, "staff", 0, 100);
    return { lines: [engine.initialize(cash, capacity, staff)], stop: false };
  }
  if (!stateCommands.has(name)) throw new lexer.LexError("SYNTAX");
  engine.requireReady();
  if (name === "STOCK") {
    lexer.validateKeys(args, ["sku", "qty", "cost", "price"], []);
    const qty = lexer.decodeInt(args, "qty", 1, 10000);
    const cost = lexer.decodeInt(args, "cost", 0, 100000);
    const price = lexer.decodeInt(args, "price", 1, 100000);
    return { lines: [engine.stock(args.sku, qty, cost, price)], stop: false };
  }
  if (name === "TICK") {
    lexer.validateKeys(args, ["demand", "staff", "marketing"], []);
    const demand = lexer.decodeInt(args, "demand", 0, 10000);
    const staff = lexer.decodeInt(args, "staff", 0, 100);
    const marketing = lexer.decodeInt(args, "marketing", 0, 10000);
    return { lines: engine.tick(demand, staff, marketing), stop: false };
  }
  if (name === "FILTER") return handleFilter(args);
  if (name === "ROLLBACK") {
    lexer.validateKeys(args, ["steps"], []);
    const steps = lexer.decodeInt(args, "steps", 1, 1000);
    return { lines: [engine.rollback(steps)], stop: false };
  }
  if (name === "REPORT") {
    lexer.validateKeys(args, [], []);
    return { lines: [metrics.renderReport(engine.state, engine.registry)], stop: false };
  }
  throw new lexer.LexError("SYNTAX");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const line = raw.trim();
    if (line === "") continue;
    try {
      const result = dispatch(lexer.parseLine(line));
      for (const output of result.lines) console.log(output);
      if (result.stop) return;
    } catch (error) {
      if (error && error.code) console.log(`ERR ${error.code}`);
      else console.log("ERR INTERNAL");
    }
  }
}

if (require.main === module) main();
