"use strict";

const { advise, changed, makePlayer, scorePlayer, statusOf } = require("./domain");
const { decodeInt, keysAre, validIdentifier, hasField } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createSearch } = require("./search");
const { evaluateMetrics } = require("./metrics");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const search = createSearch();
  const metrics = evaluateMetrics();
  let budget = null;
  let target = null;

  function active() {
    return budget !== null;
  }

  function init(fields) {
    if (!keysAre(fields, ["budget", "target"])) return { lines: ["ERR BAD_ARG"] };
    const nextBudget = decodeInt(fields.budget, 100, 100000);
    const nextTarget = decodeInt(fields.target, 1, 500);
    if (nextBudget === null || nextTarget === null) return { lines: ["ERR BAD_ARG"] };
    registry.clear();
    journal.clear();
    budget = nextBudget;
    target = nextTarget;
    return { lines: [`OK INIT budget=${budget} target=${target}`] };
  }

  function register(fields) {
    if (!active()) return { lines: ["ERR NO_SESSION"] };
    if (!keysAre(fields, ["id", "role", "pos", "res"], ["goal"])) return { lines: ["ERR BAD_ARG"] };
    const role = decodeInt(fields.role, 1, 4);
    const pos = decodeInt(fields.pos, 0, 23);
    const res = decodeInt(fields.res, 0, 1000);
    const goal = decodeInt(hasField(fields, "goal") ? fields.goal : "0", 0, 100);
    if (!validIdentifier(fields.id) || role === null || pos === null || res === null || goal === null) {
      return { lines: ["ERR BAD_ARG"] };
    }
    const player = makePlayer(fields.id, role, pos, res, goal);
    if (player === null) return { lines: ["ERR BAD_ARG"] };
    if (registry.get(fields.id) !== null) return { lines: ["ERR EXISTS"] };
    if (registry.count() >= 12) return { lines: ["ERR CAPACITY"] };
    if (registry.totalResources() + res > budget) return { lines: ["ERR BUDGET"] };
    registry.add(player);
    journal.log("REGISTER", null, player);
    return { lines: [`OK REGISTER id=${player.ident} score=${scorePlayer(player, target)} status=${statusOf(player, target)}`] };
  }

  function update(fields) {
    if (!active()) return { lines: ["ERR NO_SESSION"] };
    if (!keysAre(fields, ["id"], ["pos", "res", "goal"])) return { lines: ["ERR BAD_ARG"] };
    const player = registry.get(fields.id);
    if (player === null) return { lines: ["ERR NOT_FOUND"] };
    if (Object.keys(fields).length === 1) return { lines: ["ERR BAD_ARG"] };
    const pos = hasField(fields, "pos") ? decodeInt(fields.pos, 0, 23) : player.pos;
    const res = hasField(fields, "res") ? decodeInt(fields.res, 0, 1000) : player.res;
    const goal = hasField(fields, "goal") ? decodeInt(fields.goal, 0, 100) : player.goal;
    if (pos === null || res === null || goal === null) return { lines: ["ERR BAD_ARG"] };
    const candidate = changed(player, pos, res, goal);
    if (candidate === null) return { lines: ["ERR BAD_ARG"] };
    if (registry.totalResources() + (candidate.res - player.res) > budget) return { lines: ["ERR BUDGET"] };
    registry.put(candidate);
    journal.log("UPDATE", player, candidate);
    return { lines: [`OK UPDATE id=${candidate.ident} score=${scorePlayer(candidate, target)} status=${statusOf(candidate, target)}`] };
  }

  function remove(fields) {
    if (!active()) return { lines: ["ERR NO_SESSION"] };
    if (!keysAre(fields, ["id"])) return { lines: ["ERR BAD_ARG"] };
    const player = registry.get(fields.id);
    if (player === null) return { lines: ["ERR NOT_FOUND"] };
    registry.remove(fields.id);
    journal.log("REMOVE", player, null);
    return { lines: [`OK REMOVE id=${fields.id} remaining=${registry.count()}`] };
  }

  function evaluate(fields) {
    if (!active()) return { lines: ["ERR NO_SESSION"] };
    if (!keysAre(fields, ["id"])) return { lines: ["ERR BAD_ARG"] };
    const player = registry.get(fields.id);
    if (player === null) return { lines: ["ERR NOT_FOUND"] };
    const advice = advise(player, target);
    return { lines: [`EVAL id=${player.ident} score=${scorePlayer(player, target)} status=${statusOf(player, target)} action=${advice.action} reason=${advice.reason}`] };
  }

  function rollback(fields) {
    if (!active()) return { lines: ["ERR NO_SESSION"] };
    if (!keysAre(fields, ["steps"])) return { lines: ["ERR BAD_ARG"] };
    const steps = decodeInt(fields.steps, 1, 100);
    if (steps === null) return { lines: ["ERR BAD_ARG"] };
    const restored = journal.rollback(registry, steps);
    if (restored === 0) return { lines: ["ERR JOURNAL_EMPTY"] };
    return { lines: [`OK ROLLBACK steps=${steps} restored=${restored} count=${registry.count()}`] };
  }

  function leaderboard(fields) {
    if (!active()) return ["ERR NO_SESSION"];
    if (!keysAre(fields, ["k"], ["role", "min_score"])) return ["ERR BAD_ARG"];
    const limit = decodeInt(fields.k, 1, 20);
    const role = hasField(fields, "role") ? decodeInt(fields.role, 1, 4) : null;
    const minimum = hasField(fields, "min_score") ? decodeInt(fields.min_score, 0, 9999) : 0;
    if (limit === null || (hasField(fields, "role") && role === null)) return ["ERR BAD_ARG"];
    if (hasField(fields, "min_score") && minimum === null) return ["ERR BAD_ARG"];
    const { ranked, total } = search.topK(registry.values(), target, limit, role, minimum);
    const summary = metrics.summarize(ranked, registry.totalResources(), budget);
    const lines = [metrics.renderHeader(total, ranked.length, summary)];
    return lines.concat(metrics.renderRows(ranked, target));
  }

  return { init, register, update, remove, evaluate, rollback, leaderboard };
}

module.exports = { createOperationEngine };
