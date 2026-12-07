"use strict";
// Stateful command operations with validation, policy guards and undo.

const lex = require("./lexer");
const domain = require("./domain");
const search = require("./search");
const { evaluateMetrics, renderReport } = require("./metrics");

function createOperationEngine(registry, journal) {
  function oneId(positionals) {
    if (positionals.length !== 1) {
      throw new lex.CliError("SYNTAX");
    }
    return lex.parseIdentifier(positionals[0]);
  }

  function register(positionals, fields) {
    const rid = oneId(positionals);
    lex.requireFields(fields, ["mode", "distance", "traffic", "cost"]);
    if (registry.has(rid)) {
      throw new lex.CliError("DUP_ID");
    }
    const route = domain.buildRoute(rid, fields.mode,
      lex.parseUint(fields.distance, 1, domain.DISTANCE_MAX),
      lex.parseUint(fields.traffic, 0, 100), lex.parseUint(fields.cost, 0, domain.COST_MAX));
    journal.record("register", rid, null);
    registry.put(route);
    return "OK REGISTER id=" + rid;
  }

  function update(positionals, fields) {
    const rid = oneId(positionals);
    const keys = Object.keys(fields);
    if (keys.length === 0) {
      throw new lex.CliError("SYNTAX");
    }
    if (keys.some((key) => !["mode", "distance", "traffic", "cost"].includes(key))) {
      throw new lex.CliError("BAD_ARGS");
    }
    const current = registry.get(rid);
    if (current === undefined) {
      throw new lex.CliError("NOT_FOUND");
    }
    const mode = keys.includes("mode") ? fields.mode : current.mode;
    const distance = keys.includes("distance") ? lex.parseUint(fields.distance, 1, domain.DISTANCE_MAX) : current.distance;
    const traffic = keys.includes("traffic") ? lex.parseUint(fields.traffic, 0, 100) : current.traffic;
    const cost = keys.includes("cost") ? lex.parseUint(fields.cost, 0, domain.COST_MAX) : current.cost;
    const updated = domain.buildRoute(rid, mode, distance, traffic, cost);
    journal.record("update", rid, current);
    registry.put(updated);
    return "OK UPDATE id=" + rid;
  }

  function remove(positionals, fields) {
    if (Object.keys(fields).length > 0) {
      throw new lex.CliError("SYNTAX");
    }
    const rid = oneId(positionals);
    const current = registry.get(rid);
    if (current === undefined) {
      throw new lex.CliError("NOT_FOUND");
    }
    journal.record("remove", rid, current);
    registry.remove(rid);
    return "OK REMOVE id=" + rid;
  }

  function inspect(positionals, fields) {
    if (Object.keys(fields).length > 0) {
      throw new lex.CliError("SYNTAX");
    }
    const rid = oneId(positionals);
    const current = registry.get(rid);
    if (current === undefined) {
      throw new lex.CliError("NOT_FOUND");
    }
    return domain.renderRoute(current);
  }

  function plan(positionals, fields) {
    if (positionals.length > 0) {
      throw new lex.CliError("SYNTAX");
    }
    const allowed = ["budget", "mode", "maxdistance", "maxtraffic", "limit"];
    if (Object.keys(fields).some((key) => !allowed.includes(key))) {
      throw new lex.CliError("BAD_ARGS");
    }
    if (!Object.prototype.hasOwnProperty.call(fields, "budget")) {
      throw new lex.CliError("SYNTAX");
    }
    const budget = lex.parseUint(fields.budget, 0, domain.COST_MAX);
    const mode = Object.prototype.hasOwnProperty.call(fields, "mode") ? domain.parseMode(fields.mode) : null;
    const maxdistance = Object.prototype.hasOwnProperty.call(fields, "maxdistance")
      ? lex.parseUint(fields.maxdistance, 0, domain.DISTANCE_MAX) : domain.DISTANCE_MAX;
    const maxtraffic = Object.prototype.hasOwnProperty.call(fields, "maxtraffic")
      ? lex.parseUint(fields.maxtraffic, 0, 100) : 100;
    const limit = Object.prototype.hasOwnProperty.call(fields, "limit")
      ? lex.parseUint(fields.limit, 1, 20) : 5;
    const result = search.selectRoutes(registry.routes(), budget, mode, maxdistance, maxtraffic, limit);
    return search.renderPlan(result.eligibleCount, result.chosen, budget);
  }

  function rollback(positionals, fields) {
    if (Object.keys(fields).length > 0 || positionals.length !== 1) {
      throw new lex.CliError("SYNTAX");
    }
    const steps = lex.parseUint(positionals[0], 0, 100000);
    const done = journal.rollback(steps, registry);
    return `OK ROLLBACK steps=${done} remaining=${journal.depth()}`;
  }

  function report(positionals, fields) {
    if (positionals.length > 0 || Object.keys(fields).length > 0) {
      throw new lex.CliError("SYNTAX");
    }
    return renderReport(evaluateMetrics(registry.routes()));
  }

  return { register, update, remove, inspect, plan, rollback, report };
}

module.exports = { createOperationEngine };
