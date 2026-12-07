"use strict";
const fs = require("fs");
const { DomainError } = require("./domain");
const { createJournal } = require("./journal");
const { LexError, parseInteger, rejectUnknown, tokenize } = require("./lexer");
const { evaluateMetrics, renderDish, renderOrder } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { filterDishes, filterOrders } = require("./search");
const MUTATIONS = { REGISTER: "register", ORDER: "order", MODIFY: "modify", CANCEL: "cancel", ROLLBACK: "rollback" };
const FILTER_ARGUMENTS = new Set(["type", "id", "rest", "tag", "maxprice", "minprep", "sort", "order", "top", "status", "mode"]);
function dispatch(engine, command, args) {
  if (Object.prototype.hasOwnProperty.call(MUTATIONS, command)) return engine[MUTATIONS[command]](args);
  rejectUnknown(args, FILTER_ARGUMENTS);
  if (command === "FILTER") {
    const kind = (args.type || "dish").toLowerCase();
    if (!["dish", "order"].includes(kind)) throw new LexError("BAD_CHOICE", "type");
    let rows;
    if (kind === "dish") {
      rows = filterDishes(engine.registry, args).map((dish) => renderDish(dish));
    } else {
      rows = filterOrders(engine.registry, args).map((pair) =>
        renderOrder(pair.order, engine.registry.dishes[pair.order.did], pair.total));
    }
    return [...rows, `END count=${rows.length}`];
  }
  if (command === "REPORT") {
    rejectUnknown(args, new Set(["top"]));
    return evaluateMetrics(engine.registry, parseInteger(args, "top", 1, 5, false, 3));
  }
  throw new LexError("UNKNOWN_CMD", command);
}
function main() {
  const registry = createRegistry();
  const engine = { registry, ...createOperations(registry, createJournal()) };
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    try {
      const parsed = tokenize(lines[index]);
      if (parsed === null) continue;
      if (["EXIT", "QUIT"].includes(parsed.command)) break;
      const output = dispatch(engine, parsed.command, parsed.args);
      for (const line of output) console.log(line);
    } catch (error) {
      if (error instanceof LexError || error instanceof DomainError) console.log(`ERR ${error.code}`);
      else console.log("ERR INTERNAL");
    }
  }
}
main();
module.exports = { dispatch, main };
