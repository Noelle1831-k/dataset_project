"use strict";

const { STAT_FIELDS, DomainError, buildQuest } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { applyFilter, leaderboard } = require("./search");
const { renderQuests, renderLeaderboard } = require("./metrics");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function only(fields, allowed, required) {
    for (const key of required) {
      if (fields[key] === undefined) throw new DomainError("BAD_ARG", `missing ${key}`);
    }
    for (const key of Object.keys(fields)) {
      if (!allowed.includes(key)) throw new DomainError("BAD_ARG", `unknown ${key}`);
    }
  }

  function register(fields) {
    const allowed = ["id", ...STAT_FIELDS];
    only(fields, allowed, allowed);
    const quest = buildQuest(fields);
    registry.add(quest);
    journal.record("register", undefined, quest.snapshot());
    return [`OK REGISTERED id=${quest.qid()} score=${quest.score()} band=${quest.band()} alert=${quest.alert()}`];
  }

  function update(fields) {
    only(fields, ["id", ...STAT_FIELDS], ["id"]);
    const changes = {};
    for (const key of STAT_FIELDS) if (fields[key] !== undefined) changes[key] = fields[key];
    if (Object.keys(changes).length === 0) throw new DomainError("BAD_ARG", "no update fields");
    const before = registry.get(fields.id);
    const quest = buildQuest(before.snapshot(), changes);
    registry.replace(quest);
    journal.record("update", before.snapshot(), quest.snapshot());
    return [`OK UPDATED id=${quest.qid()} score=${quest.score()} band=${quest.band()} alert=${quest.alert()}`];
  }

  function remove(fields) {
    only(fields, ["id"], ["id"]);
    const before = registry.get(fields.id);
    registry.remove(fields.id);
    journal.record("remove", before.snapshot(), undefined);
    return [`OK REMOVED id=${before.qid()}`];
  }

  function applyFilterCommand(fields) {
    only(fields, ["id", "tier", "min", "max", "sort", "order", "top"], []);
    return renderQuests(applyFilter(registry.all(), fields), "FILTER");
  }

  function leaderboardCommand(fields) {
    only(fields, ["k"], ["k"]);
    if (!/^[0-9]{1,9}$/.test(fields.k)) throw new DomainError("BAD_ARG", "k must be an integer");
    const k = parseInt(fields.k, 10);
    if (k < 1 || k > 100) throw new DomainError("RANGE", "k outside 1..100");
    return renderLeaderboard(leaderboard(registry.all(), k));
  }

  function rollback(fields) {
    only(fields, ["n"], ["n"]);
    if (!/^[0-9]{1,9}$/.test(fields.n)) throw new DomainError("BAD_ARG", "n must be an integer");
    const n = parseInt(fields.n, 10);
    if (n < 1 || n > 50) throw new DomainError("RANGE", "n outside 1..50");
    const reverted = journal.rollback(registry, n);
    return [`OK ROLLBACK reverted=${reverted} remaining=${journal.size()}`];
  }

  return { registry, journal, register, update, remove, applyFilterCommand, leaderboardCommand, rollback };
}

module.exports = { createEngine };
