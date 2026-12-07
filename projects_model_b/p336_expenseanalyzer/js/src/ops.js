"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");

function createOperationEngine(registry, journal) {
  let budget = 0;

  function remember() {
    journal.remember(registry.snapshot(), budget);
  }

  function applyRegister(args) {
    lexer.requireArity(args, 4);
    const recordId = lexer.parseName(args[0], lexer.ID_MAX, "id");
    const category = lexer.parseName(args[1], lexer.CATEGORY_MAX, "category");
    const amount = lexer.parseInteger(args[2], 1, lexer.AMOUNT_MAX, "amount");
    const flag = lexer.parseInteger(args[3], 0, 1, "essential");
    if (registry.contains(recordId)) {
      throw new lexer.ProtocolError("CONFLICT", "duplicate id");
    }
    if (registry.size() >= 2000) {
      throw new lexer.ProtocolError("LIMIT", "capacity");
    }
    remember();
    registry.insert(domain.createExpense(recordId, category, amount, flag));
    return [`OK REGISTERED ${recordId}`];
  }

  function applyUpdate(args) {
    lexer.requireArity(args, 2);
    const recordId = lexer.parseName(args[0], lexer.ID_MAX, "id");
    const amount = lexer.parseInteger(args[1], 1, lexer.AMOUNT_MAX, "amount");
    const old = registry.get(recordId);
    if (old === undefined) {
      throw new lexer.ProtocolError("NOT_FOUND", "id");
    }
    remember();
    registry.put(domain.createExpense(recordId, old.category, amount, old.essential));
    return [`OK UPDATED ${recordId}`];
  }

  function applyRemove(args) {
    lexer.requireArity(args, 1);
    const recordId = lexer.parseName(args[0], lexer.ID_MAX, "id");
    if (registry.get(recordId) === undefined) {
      throw new lexer.ProtocolError("NOT_FOUND", "id");
    }
    remember();
    registry.remove(recordId);
    return [`OK REMOVED ${recordId}`];
  }

  function applyInspect(args) {
    lexer.requireArity(args, 1);
    const recordId = lexer.parseName(args[0], lexer.ID_MAX, "id");
    const item = registry.get(recordId);
    if (item === undefined) {
      throw new lexer.ProtocolError("NOT_FOUND", "id");
    }
    return metrics.renderRecord(item);
  }

  function applyFilter(args) {
    lexer.requireArity(args, 3);
    let category = args[0];
    if (category !== "*") {
      category = lexer.parseName(category, lexer.CATEGORY_MAX, "category");
    }
    const low = lexer.parseInteger(args[1], 0, lexer.BUDGET_MAX, "min");
    const high = lexer.parseInteger(args[2], 0, lexer.BUDGET_MAX, "max");
    if (low > high) {
      throw new lexer.ProtocolError("DOMAIN", "range");
    }
    return metrics.renderFilter(search.filterRecords(registry.records(), category, low, high));
  }

  function applyLeaderboard(args) {
    lexer.requireArity(args, 1);
    const limit = lexer.parseInteger(args[0], 1, 100, "k");
    return metrics.renderLeaderboard(search.rankCategories(registry.categoryTotals(), limit));
  }

  function applyReport(args) {
    lexer.requireArity(args, 0);
    return metrics.renderReport(metrics.calculate(registry.records(), budget));
  }

  function applyBudget(args) {
    lexer.requireArity(args, 1);
    const amount = lexer.parseInteger(args[0], 0, lexer.BUDGET_MAX, "budget");
    remember();
    budget = amount;
    return [`OK BUDGET ${amount}`];
  }

  function applyRollback(args) {
    lexer.requireArity(args, 1);
    const steps = lexer.parseInteger(args[0], 1, 100000, "steps");
    if (journal.depth() === 0) {
      throw new lexer.ProtocolError("EMPTY", "history");
    }
    const saved = journal.rollback(steps);
    if (saved === undefined) {
      throw new lexer.ProtocolError("ROLLBACK", "range");
    }
    registry.restore(saved.entries);
    budget = saved.budget;
    return [`OK ROLLBACK ${steps}`];
  }

  function dispatch(command, args) {
    switch (command) {
      case "REGISTER": return applyRegister(args);
      case "UPDATE": return applyUpdate(args);
      case "REMOVE": return applyRemove(args);
      case "INSPECT": return applyInspect(args);
      case "FILTER": return applyFilter(args);
      case "LEADERBOARD": return applyLeaderboard(args);
      case "REPORT": return applyReport(args);
      case "BUDGET": return applyBudget(args);
      case "ROLLBACK": return applyRollback(args);
      default: throw new lexer.ProtocolError("SYNTAX", "unknown command");
    }
  }

  function execute(command, args) {
    try {
      return dispatch(command, args);
    } catch (error) {
      if (error instanceof lexer.ProtocolError) {
        return [`ERR ${error.code}`];
      }
      return ["ERR DOMAIN"];
    }
  }

  return { execute, getBudget: () => budget };
}

module.exports = { createOperationEngine };
