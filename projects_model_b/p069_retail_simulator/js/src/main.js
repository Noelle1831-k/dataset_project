"use strict";

const fs = require("fs");
const {
  LexFailure,
  decodeNonNegative,
  decodeSku,
  parseCommand,
  requireKeys,
} = require("./lexer");
const { DomainFailure, equityValue } = require("./domain");
const { createEngine } = require("./ops");
const {
  calculateKpis,
  renderFilter,
  renderReport,
} = require("./metrics");
const { parseFilter, filterProducts, topProducts } = require("./search");

function allowOnly(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      throw new LexFailure("ERR SYNTAX");
    }
  }
}

function handleCommand(engine, command, fields) {
  if (command === "INIT") {
    requireKeys(fields, ["capital", "reputation"]);
    const capital = decodeNonNegative(fields.capital);
    const reputation = decodeNonNegative(fields.reputation);
    const state = engine.initialize(capital, reputation);
    return {
      lines: [
        `OK INIT capital=${state.capital} reputation=${state.reputation} ` +
          `tick=${state.tick} products=0`,
      ],
      stop: false,
    };
  }
  if (command === "OPEN") {
    requireKeys(fields, ["sku", "price", "cost", "stock"]);
    const sku = decodeSku(fields.sku);
    const price = decodeNonNegative(fields.price);
    const cost = decodeNonNegative(fields.cost);
    const stock = decodeNonNegative(fields.stock);
    const item = engine.openProduct(sku, price, cost, stock);
    const state = engine.getState();
    return {
      lines: [
        `OK OPEN sku=${item.sku} price=${item.price} cost=${item.cost} ` +
          `stock=${item.stock} capital=${state.capital} ` +
          `equity=${equityValue(state)}`,
      ],
      stop: false,
    };
  }
  if (command === "UPDATE") {
    allowOnly(fields, ["sku", "price", "stock"]);
    if (!Object.prototype.hasOwnProperty.call(fields, "sku")) {
      throw new LexFailure("ERR SYNTAX");
    }
    const sku = decodeSku(fields.sku);
    const price =
      fields.price === undefined ? null : decodeNonNegative(fields.price);
    const stock =
      fields.stock === undefined ? null : decodeNonNegative(fields.stock);
    const item = engine.updateProduct(sku, price, stock);
    const state = engine.getState();
    return {
      lines: [
        `OK UPDATE sku=${item.sku} price=${item.price} stock=${item.stock} ` +
          `capital=${state.capital} equity=${equityValue(state)}`,
      ],
      stop: false,
    };
  }
  if (command === "STEP") {
    requireKeys(fields, ["ticks"]);
    const ticks = decodeNonNegative(fields.ticks);
    const result = engine.step(ticks);
    const state = engine.getState();
    return {
      lines: [
        `OK STEP tick=${state.tick} sold=${result.sold} ` +
          `revenue=${result.revenue} margin=${result.margin} ` +
          `stockouts=${result.stockouts} reputation=${state.reputation} ` +
          `capital=${state.capital}`,
      ],
      stop: false,
    };
  }
  if (command === "ROLLBACK") {
    allowOnly(fields, ["steps"]);
    const steps =
      fields.steps === undefined ? 1 : decodeNonNegative(fields.steps);
    const state = engine.rollback(steps);
    return {
      lines: [
        `OK ROLLBACK steps=${steps} tick=${state.tick} ` +
          `products=${Object.keys(state.products).length} ` +
          `capital=${state.capital}`,
      ],
      stop: false,
    };
  }
  if (command === "FILTER") {
    engine.ensureActive();
    const criteria = parseFilter(fields);
    const result = filterProducts(engine.getState(), criteria);
    return { lines: renderFilter(result.matched, result.rows), stop: false };
  }
  if (command === "REPORT") {
    engine.ensureActive();
    allowOnly(fields, ["top"]);
    const top = fields.top === undefined ? 3 : decodeNonNegative(fields.top);
    if (top < 0 || top > 10) {
      throw new DomainFailure("ERR ARG");
    }
    const summary = engine.summarize();
    const kpis = calculateKpis(engine.getState());
    const ranked = topProducts(engine.getState(), top);
    return { lines: renderReport(summary, kpis, ranked), stop: false };
  }
  throw new LexFailure("ERR SYNTAX");
}

function runCli(input) {
  const engine = createEngine();
  const output = [];
  for (const raw of input.split(/\r?\n/)) {
    if (raw.trim().length === 0) {
      continue;
    }
    try {
      const parsed = parseCommand(raw);
      if (parsed.stop) {
        break;
      }
      const result = handleCommand(engine, parsed.command, parsed.fields);
      for (const line of result.lines) {
        output.push(line);
      }
    } catch (error) {
      if (error instanceof LexFailure || error instanceof DomainFailure) {
        output.push(error.code);
      } else {
        output.push("ERR ARG");
      }
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = runCli(input);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
}

if (require.main === module) {
  main();
}

module.exports = { handleCommand, runCli };
