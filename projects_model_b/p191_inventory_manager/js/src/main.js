"use strict";

const fs = require("fs");
const { DomainError, MAX_MONEY, MAX_UNITS, stockStatus } = require("./domain");
const {
  LexError, parseRequest, parseIntStrict, validateFields,
} = require("./lexer");
const { createEngine } = require("./ops");
const { evaluate, reportLine, serviceScore } = require("./metrics");
const { filterItems, leaderboard } = require("./search");

function itemLine(prefix, item) {
  return `${prefix} sku=${item.sku} stock=${item.stock} cost=${item.unitCost} ` +
    `price=${item.price} reorder=${item.reorder} value=${item.stock * item.unitCost} ` +
    `status=${stockStatus(item)}`;
}

function handleLine(engine, line) {
  const request = parseRequest(line);
  if (request === null) {
    return { lines: [], stop: false };
  }
  const { command, fields } = request;
  if (command === "EXIT" || command === "QUIT") {
    validateFields(fields, [], []);
    return { lines: [], stop: true };
  }
  if (command === "INIT") {
    validateFields(fields, ["capacity", "budget"], ["capacity", "budget"]);
    const capacity = parseIntStrict(fields.capacity, 0, MAX_UNITS);
    const budget = parseIntStrict(fields.budget, 0, MAX_MONEY);
    engine.reset(capacity, budget);
    return {
      lines: [`OK INIT capacity=${capacity} budget=${budget}`],
      stop: false,
    };
  }
  if (command === "ADD") {
    const allowed = ["sku", "price", "cost", "reorder"];
    validateFields(fields, allowed, allowed);
    const price = parseIntStrict(fields.price, 0, MAX_MONEY);
    const cost = parseIntStrict(fields.cost, 0, MAX_MONEY);
    const reorder = parseIntStrict(fields.reorder, 0, MAX_UNITS);
    const item = engine.add(fields.sku, price, cost, reorder);
    return {
      lines: [`OK ADD sku=${item.sku} price=${item.price} cost=${item.unitCost} ` +
        `reorder=${item.reorder}`],
      stop: false,
    };
  }
  if (command === "RECEIVE") {
    validateFields(fields, ["sku", "qty", "unit_cost"], ["sku", "qty"]);
    const qty = parseIntStrict(fields.qty, 1, MAX_UNITS);
    const incoming = Object.prototype.hasOwnProperty.call(fields, "unit_cost")
      ? parseIntStrict(fields.unit_cost, 0, MAX_MONEY) : undefined;
    const item = engine.receive(fields.sku, qty, incoming);
    return {
      lines: [`OK RECEIVE sku=${item.sku} qty=${qty} stock=${item.stock} ` +
        `unit_cost=${item.unitCost} cash=${engine.state.cash}`],
      stop: false,
    };
  }
  if (command === "SELL") {
    validateFields(fields, ["sku", "qty", "price"], ["sku", "qty"]);
    const qty = parseIntStrict(fields.qty, 1, MAX_UNITS);
    const salePrice = Object.prototype.hasOwnProperty.call(fields, "price")
      ? parseIntStrict(fields.price, 0, MAX_MONEY) : undefined;
    const result = engine.sell(fields.sku, qty, salePrice);
    return {
      lines: [`OK SELL sku=${result.item.sku} qty=${qty} sold=${result.filled} ` +
        `stock=${result.item.stock} revenue=${result.earned} ` +
        `stockout=${result.shortfall}`],
      stop: false,
    };
  }
  if (command === "FILTER") {
    validateFields(fields, ["min_stock", "max_stock", "sort", "top"], []);
    const low = Object.prototype.hasOwnProperty.call(fields, "min_stock")
      ? parseIntStrict(fields.min_stock, 0, MAX_UNITS) : 0;
    const high = Object.prototype.hasOwnProperty.call(fields, "max_stock")
      ? parseIntStrict(fields.max_stock, 0, MAX_UNITS) : MAX_UNITS;
    if (low > high) {
      throw new LexError("RANGE");
    }
    const sortKey = Object.prototype.hasOwnProperty.call(fields, "sort")
      ? fields.sort : "sku";
    if (!["stock", "value", "sku"].includes(sortKey)) {
      throw new LexError("ARG");
    }
    const top = Object.prototype.hasOwnProperty.call(fields, "top")
      ? parseIntStrict(fields.top, 1, 1000) : 1000;
    engine.ensureActive();
    const matches = filterItems(engine.registry, low, high, sortKey, top);
    const lines = [`OK FILTER count=${matches.length}`];
    matches.forEach((item) => lines.push(itemLine("ITEM", item)));
    return { lines, stop: false };
  }
  if (command === "ROLLBACK") {
    validateFields(fields, ["steps"], ["steps"]);
    const steps = parseIntStrict(fields.steps, 1, 100000);
    const remaining = engine.rollback(steps);
    return {
      lines: [`OK ROLLBACK steps=${steps} remaining=${remaining}`],
      stop: false,
    };
  }
  if (command === "REPORT") {
    validateFields(fields, ["sku", "top"], []);
    if (Object.prototype.hasOwnProperty.call(fields, "sku") &&
        Object.prototype.hasOwnProperty.call(fields, "top")) {
      throw new LexError("ARG");
    }
    engine.ensureActive();
    const lines = [reportLine(evaluate(engine.registry, engine.state))];
    if (Object.prototype.hasOwnProperty.call(fields, "sku")) {
      const item = engine.registry.get(fields.sku);
      lines.push(`${itemLine("SKU", item)} received=${item.received} ` +
        `sold=${item.sold} stockouts=${item.stockouts} ` +
        `service_bps=${serviceScore(item)}`);
    } else if (Object.prototype.hasOwnProperty.call(fields, "top")) {
      const top = parseIntStrict(fields.top, 1, 1000);
      const ranked = leaderboard(engine.registry, top);
      for (let index = 0; index < ranked.length; index += 1) {
        const row = ranked[index];
        lines.push(`RANK rank=${index + 1} sku=${row.sku} score=${row.score} ` +
          `sold=${row.sold} received=${row.item.received} ` +
          `stock=${row.item.stock}`);
      }
    }
    return { lines, stop: false };
  }
  throw new LexError("COMMAND");
}

function run(input) {
  const engine = createEngine();
  const rawLines = input.split(/\r?\n/);
  for (let index = 0; index < rawLines.length; index += 1) {
    try {
      const result = handleLine(engine, rawLines[index]);
      for (const line of result.lines) {
        console.log(line);
      }
      if (result.stop) {
        return 0;
      }
    } catch (error) {
      if (error instanceof LexError || error instanceof DomainError) {
        console.log(`ERR ${error.code}`);
      } else {
        console.log("ERR STATE");
      }
    }
  }
  return 0;
}

const input = fs.readFileSync(0, "utf8");
process.exitCode = run(input);
