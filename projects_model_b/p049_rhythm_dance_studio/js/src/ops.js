'use strict';
// Stateful operations: capacity policy, mutation journaling, alert triggers.
const { createClass, styleOk, fieldOk, boundsFor } = require("./domain");
const { validId, parseInteger } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const metrics = require("./metrics");
const search = require("./search");

const MAX_CLASSES = 200;

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  let version = 0;

  function commit(item) {
    version += 1;
    journal.push(registry.snapshot());
    const head = " score=" + item.score() + " status=" + item.status();
    const lines = [head];
    if (item.status() === "HOT") {
      lines.push("ALERT id=" + item.cid + " status=HOT");
    }
    return lines;
  }

  function register(args) {
    const cid = args[0];
    const style = args[1].toUpperCase();
    if (!validId(cid)) {
      return ["ERR ARG_TYPE"];
    }
    if (registry.contains(cid)) {
      return ["ERR DUP_ID"];
    }
    if (!styleOk(style)) {
      return ["ERR ARG_RANGE"];
    }
    const level = parseInteger(args[2], 1, 5);
    if (!level.ok) {
      return ["ERR " + level.code];
    }
    const fee = parseInteger(args[3], 0, 1000000);
    if (!fee.ok) {
      return ["ERR " + fee.code];
    }
    if (registry.count() >= MAX_CLASSES) {
      return ["ERR CAPACITY"];
    }
    const item = createClass(cid, style, level.value, fee.value);
    registry.insert(item);
    const tail = commit(item);
    return ["OK REGISTER id=" + cid + tail[0]].concat(tail.slice(1));
  }

  function update(args) {
    const cid = args[0];
    const field = args[1].toUpperCase();
    const item = registry.get(cid);
    if (item === undefined) {
      return ["ERR NOT_FOUND"];
    }
    if (!fieldOk(field)) {
      return ["ERR BAD_FIELD"];
    }
    const bounds = boundsFor(field);
    const value = parseInteger(args[2], bounds[0], bounds[1]);
    if (!value.ok) {
      return ["ERR " + value.code];
    }
    if (field === "LEVEL") {
      item.level = value.value;
    } else if (field === "FEE") {
      item.fee = value.value;
    } else if (field === "ENROLLED") {
      item.enrolled = value.value;
    } else {
      item.rating = value.value;
    }
    const tail = commit(item);
    const head = "OK UPDATE id=" + cid + " field=" + field + " value=" + value.value;
    return [head + tail[0]].concat(tail.slice(1));
  }

  function remove(args) {
    const cid = args[0];
    const item = registry.remove(cid);
    if (item === null) {
      return ["ERR NOT_FOUND"];
    }
    version += 1;
    journal.push(registry.snapshot());
    return ["OK REMOVE id=" + cid + " remaining=" + registry.count()];
  }

  function rollback(args) {
    const steps = parseInteger(args[0], 1, 1000000);
    if (!steps.ok) {
      return ["ERR " + steps.code];
    }
    const replay = journal.rewind(steps.value);
    if (!replay.ok) {
      return ["ERR NO_HISTORY"];
    }
    registry.restore(replay.snap);
    return ["OK ROLLBACK steps=" + steps.value + " remaining=" + registry.count()];
  }

  function filterCmd(args) {
    const style = args[0].toUpperCase();
    if (style !== "*" && !styleOk(style)) {
      return ["ERR ARG_RANGE"];
    }
    const minLevel = parseInteger(args[1], 0, 5);
    if (!minLevel.ok) {
      return ["ERR " + minLevel.code];
    }
    const maxFee = parseInteger(args[2], 0, 1000000);
    if (!maxFee.ok) {
      return ["ERR " + maxFee.code];
    }
    const hits = search.filterClasses(registry.ordered(), style, minLevel.value, maxFee.value);
    const lines = ["OK FILTER count=" + hits.length];
    hits.forEach((item) => lines.push(metrics.formatClass(item)));
    return lines;
  }

  function leaderboard(args) {
    const top = parseInteger(args[0], 1, 100);
    if (!top.ok) {
      return ["ERR " + top.code];
    }
    const ranked = search.leaderboard(registry.ordered(), top.value);
    const lines = ["OK LEADERBOARD count=" + ranked.length];
    ranked.forEach((item, index) => lines.push(metrics.formatRank(index + 1, item)));
    return lines;
  }

  function report() {
    return [metrics.formatReport(metrics.analyze(registry.ordered()))];
  }

  return {
    registry,
    journal,
    router: { REGISTER: register, UPDATE: update, REMOVE: remove, ROLLBACK: rollback,
      FILTER: filterCmd, LEADERBOARD: leaderboard, REPORT: report }
  };
}

module.exports = { createEngine, MAX_CLASSES };
