"use strict";

const {
  splitTokens,
  isIdent,
  decodePositive,
  decodeNonnegative,
  parseKeyValue,
} = require("./lexer");
const { buildUnit, unitLine, STATUS_VALUES } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { filterUnits, topK } = require("./search");
const { buildReport } = require("./metrics");

function fail(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function arity(tokens, expected) {
    if (tokens.length !== expected) {
      throw fail("SYNTAX");
    }
  }

  function handleRegister(tokens) {
    arity(tokens, 6);
    const total = decodePositive(tokens[3]);
    const covered = decodeNonnegative(tokens[4]);
    const threshold = decodeNonnegative(tokens[5]);
    const unit = buildUnit(tokens[1], tokens[2], total, covered, threshold);
    if (registry.contains(unit.id)) {
      throw fail("DUP_ID");
    }
    journal.record(registry);
    registry.add(unit);
    return [`OK REGISTERED ${unit.id} ${unit.bps}`];
  }

  function handleUpdate(tokens) {
    if (tokens.length !== 4 && tokens.length !== 5) {
      throw fail("SYNTAX");
    }
    const old = registry.get(tokens[1]);
    const total = decodePositive(tokens[2]);
    const covered = decodeNonnegative(tokens[3]);
    const threshold = tokens.length === 4 ? old.threshold : decodeNonnegative(tokens[4]);
    const unit = buildUnit(tokens[1], old.path, total, covered, threshold);
    journal.record(registry);
    registry.replace(unit);
    return [`OK UPDATED ${unit.id} ${unit.bps}`];
  }

  function handleRemove(tokens) {
    arity(tokens, 2);
    if (!isIdent(tokens[1])) {
      throw fail("BAD_ID");
    }
    const unit = registry.get(tokens[1]);
    journal.record(registry);
    registry.remove(tokens[1]);
    return [`OK REMOVED ${unit.id}`];
  }

  function handleInspect(tokens) {
    arity(tokens, 2);
    return [unitLine(registry.get(tokens[1]))];
  }

  function handleFilter(tokens) {
    let low = 0;
    let high = 10000;
    let wanted = null;
    for (const token of tokens.slice(1)) {
      const pair = parseKeyValue(token);
      if (pair.key === "min") {
        low = decodeNonnegative(pair.value);
      } else if (pair.key === "max") {
        high = decodeNonnegative(pair.value);
      } else if (pair.key === "status") {
        wanted = pair.value.toUpperCase();
      } else {
        throw fail("SYNTAX");
      }
    }
    if (low > high) {
      throw fail("RANGE");
    }
    if (wanted !== null && !STATUS_VALUES.includes(wanted)) {
      throw fail("BAD_STATUS");
    }
    const result = filterUnits(registry.list(), low, high, wanted);
    return result.length === 0 ? ["EMPTY"] : result.map(unitLine);
  }

  function handleLeaderboard(tokens) {
    if (tokens.length > 2) {
      throw fail("SYNTAX");
    }
    const count = tokens.length === 1 ? 5 : decodePositive(tokens[1]);
    const rows = topK(registry.list(), count);
    if (rows.length === 0) {
      return ["EMPTY"];
    }
    return rows.map((unit, index) => `RANK ${index + 1} ${unit.id} ${unit.bps}`);
  }

  function handleReport(tokens) {
    arity(tokens, 1);
    return buildReport(registry.list());
  }

  function handleRollback(tokens) {
    arity(tokens, 2);
    const steps = decodeNonnegative(tokens[1]);
    if (steps < 1) {
      throw fail("RANGE");
    }
    if (journal.depth() === 0) {
      throw fail("NO_HISTORY");
    }
    const remaining = journal.rollback(registry, steps);
    return [`OK ROLLBACK ${steps} ${remaining}`];
  }

  const handlers = {
    REGISTER: handleRegister,
    UPDATE: handleUpdate,
    REMOVE: handleRemove,
    INSPECT: handleInspect,
    FILTER: handleFilter,
    LEADERBOARD: handleLeaderboard,
    REPORT: handleReport,
    ROLLBACK: handleRollback,
  };

  function execute(tokens) {
    if (tokens.length === 0) {
      return { lines: [], stop: false };
    }
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      arity(tokens, 1);
      return { lines: [], stop: true };
    }
    const handler = handlers[command];
    if (handler === undefined) {
      throw fail("UNKNOWN_COMMAND");
    }
    return { lines: handler(tokens), stop: false };
  }

  function tokenize(line) {
    return splitTokens(line);
  }

  return { execute, tokenize };
}

module.exports = { createEngine };
