"use strict";

const domain = require("./domain");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { LexError } = require("./lexer");
const { createRegistry } = require("./registry");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const counters = { commands: 0, ticks: 0, rollbacks: 0 };

  function requireTimer(ident) {
    const timer = registry.get(ident);
    if (timer === null) {
      throw new LexError("NOT_FOUND", `id=${ident}`);
    }
    return timer;
  }

  function register(ident, phase, turns, budget, alert) {
    const timer = domain.createTimer(ident, phase, turns, budget, alert);
    if (!registry.add(timer)) {
      throw new LexError("DUP", `id=${ident}`);
    }
    journal.record("REGISTER", ident, null);
    counters.commands += 1;
    return [`OK REGISTER id=${ident} phase=${phase} turns=${turns} budget=${budget} alert=${alert}`];
  }

  function tick(ident, seconds) {
    const timer = requireTimer(ident);
    const before = domain.snapshot(timer);
    const outcome = domain.consume(timer, seconds);
    if (outcome === null) {
      throw new LexError("STATE", `id=${ident}`);
    }
    journal.record("TICK", ident, before);
    counters.commands += 1;
    counters.ticks += 1;
    const lines = [];
    if (outcome.alerted) {
      lines.push(`ALERT id=${ident} remaining=${domain.remaining(timer)}`);
    }
    lines.push(`OK TICK id=${ident} used=${timer.used} remaining=${domain.remaining(timer)} turns=${timer.turns} state=${timer.status}`);
    return lines;
  }

  function hold(ident) {
    const timer = requireTimer(ident);
    const before = domain.snapshot(timer);
    if (!domain.hold(timer)) {
      throw new LexError("STATE", `id=${ident}`);
    }
    journal.record("HOLD", ident, before);
    counters.commands += 1;
    return [`OK HOLD id=${ident} state=${timer.status}`];
  }

  function resume(ident) {
    const timer = requireTimer(ident);
    const before = domain.snapshot(timer);
    if (!domain.resume(timer)) {
      throw new LexError("STATE", `id=${ident}`);
    }
    journal.record("RESUME", ident, before);
    counters.commands += 1;
    return [`OK RESUME id=${ident} state=${timer.status}`];
  }

  function nextTurn(ident) {
    const timer = requireTimer(ident);
    const before = domain.snapshot(timer);
    if (!domain.endTurn(timer)) {
      throw new LexError("STATE", `id=${ident}`);
    }
    journal.record("NEXT", ident, before);
    counters.commands += 1;
    return [`OK NEXT id=${ident} turns=${timer.turns} state=${timer.status}`];
  }

  function rollback(count) {
    if (count < 1) {
      throw new LexError("ARG", "range=n");
    }
    const batch = journal.take(count);
    if (batch === null) {
      throw new LexError("RANGE", `n=${count}`);
    }
    for (let i = batch.length - 1; i >= 0; i -= 1) {
      registry.restoreEntry(batch[i].ident, batch[i].before);
    }
    counters.rollbacks += 1;
    counters.commands += 1;
    return [`OK ROLLBACK n=${count} restored=${batch.length} timers=${registry.size()}`];
  }

  function filter(phase, state, alert) {
    const rows = search.select(registry.sortedItems(), phase, state, alert);
    return metrics.renderFilter(rows);
  }

  function rank(limit, phase) {
    const rows = search.topK(registry.sortedItems(), limit, phase);
    return metrics.renderRank(rows);
  }

  function report(ident) {
    const timer = requireTimer(ident);
    return [`REPORT id=${timer.ident} phase=${timer.phase} state=${timer.status} turns=${timer.turns} used=${timer.used} budget=${timer.budget} alert=${timer.alert} elapsed=${timer.elapsed} alerts=${timer.alerts} flagged=${timer.flagged ? "yes" : "no"}`];
  }

  function stats() {
    return metrics.renderStats(registry.sortedItems(), counters.ticks, counters.rollbacks);
  }

  return { registry, journal, counters, register, tick, hold, resume, nextTurn, rollback, filter, rank, report, stats };
}

module.exports = { createEngine };
