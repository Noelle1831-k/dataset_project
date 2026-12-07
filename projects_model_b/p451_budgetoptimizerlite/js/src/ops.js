"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");

function createEngine(registry, journal) {
  const engine = { registry, journal, alerts: 0 };

  engine.register = function register(ident, limitToken) {
    if (!lexer.isIdentifier(ident)) {
      return [metrics.errBadArg("id")];
    }
    const decoded = lexer.decodeInt(limitToken, domain.MIN_LIMIT, domain.MAX_LIMIT);
    if (!decoded.ok) {
      return [metrics.errBadArg("limit")];
    }
    if (registry.has(ident)) {
      return [metrics.errDupId(ident)];
    }
    journal.record(registry.items(), engine.alerts);
    registry.add(domain.createEnvelope(ident, decoded.value));
    return [`OK REGISTER id=${ident} limit=${decoded.value} spent=0`];
  };

  engine.spend = function spend(ident, amountToken) {
    if (!lexer.isIdentifier(ident)) {
      return [metrics.errBadArg("id")];
    }
    const decoded = lexer.decodeInt(amountToken, lexer.MIN_AMOUNT, lexer.MAX_AMOUNT);
    if (!decoded.ok) {
      return [metrics.errBadArg("amount")];
    }
    const env = registry.get(ident);
    if (env === null) {
      return [metrics.errNoId(ident)];
    }
    const wasOver = env.spent > env.limit;
    journal.record(registry.items(), engine.alerts);
    env.spent += decoded.value;
    const lines = [
      `OK SPEND id=${ident} amount=${decoded.value} spent=${env.spent} ` +
      `remaining=${domain.remainingOf(env)} util=${domain.utilBps(env)} status=${domain.statusOf(env)}`,
    ];
    if (!wasOver && env.spent > env.limit) {
      engine.alerts += 1;
      lines.push(`ALERT over id=${ident} over_by=${env.spent - env.limit}`);
    }
    return lines;
  };

  engine.adjust = function adjust(ident, deltaToken) {
    if (!lexer.isIdentifier(ident)) {
      return [metrics.errBadArg("id")];
    }
    const decoded = lexer.decodeInt(deltaToken, -domain.MAX_LIMIT, domain.MAX_LIMIT);
    if (!decoded.ok) {
      return [metrics.errBadArg("delta")];
    }
    const env = registry.get(ident);
    if (env === null) {
      return [metrics.errNoId(ident)];
    }
    const newLimit = env.limit + decoded.value;
    if (newLimit < domain.MIN_LIMIT || newLimit > domain.MAX_LIMIT) {
      return [metrics.errBadArg("limit")];
    }
    if (newLimit < env.spent) {
      return [`ERR BUDGET_BELOW_SPEND ${ident}`];
    }
    journal.record(registry.items(), engine.alerts);
    env.limit = newLimit;
    return [`OK ADJUST id=${ident} limit=${newLimit} delta=${decoded.value} ` +
      `util=${domain.utilBps(env)} status=${domain.statusOf(env)}`];
  };

  engine.remove = function remove(ident) {
    if (!lexer.isIdentifier(ident)) {
      return [metrics.errBadArg("id")];
    }
    const env = registry.get(ident);
    if (env === null) {
      return [metrics.errNoId(ident)];
    }
    journal.record(registry.items(), engine.alerts);
    registry.drop(ident);
    return [`OK REMOVE id=${ident} limit=${env.limit} spent=${env.spent}`];
  };

  return engine;
}

module.exports = { createEngine };
