"use strict";

const { DEFAULTS, LIMITS, MAX_ROLLS, REPEAT, advance } = require("./domain");
const { createJournal } = require("./journal");
const { collect } = require("./lexer");
const { createRegistry } = require("./registry");

const EVAL_ID = [1, 2147483646];

function createEngine() {
  let ready = false;
  let cfg = Object.assign({}, DEFAULTS);
  let rng = 1;
  let streak = 0;
  let registry = createRegistry();
  let journal = createJournal();

  function init(args) {
    const parsed = collect(args, LIMITS, {});
    if (parsed.error) {
      return { error: parsed.error, lines: [] };
    }
    cfg = Object.assign({}, DEFAULTS, parsed.values);
    rng = cfg.seed > 0 ? cfg.seed : 1;
    streak = 0;
    registry = createRegistry();
    journal = createJournal();
    ready = true;
    const text = `OK INIT SIDES=${cfg.sides} COUNT=${cfg.count} SEED=${cfg.seed} THRESH=${cfg.threshold}`;
    return { lines: [text] };
  }

  function checkAlert(record) {
    if (cfg.threshold <= 0 || record.sum < cfg.threshold) {
      streak = 0;
      return [];
    }
    streak += 1;
    const lines = [`ALERT ID=${record.id} SUM=${record.sum}`];
    if (streak === 3) {
      lines.push("ALERT STREAK=3");
    }
    return lines;
  }

  function roll(args) {
    if (!ready) {
      return { error: "ERR STATE", lines: [] };
    }
    const parsed = collect(args, { n: REPEAT }, { n: 1 });
    if (parsed.error) {
      return { error: parsed.error, lines: [] };
    }
    const repeats = parsed.values.n;
    if (registry.size() + repeats > MAX_ROLLS) {
      return { error: "ERR RANGE", lines: [] };
    }
    const lines = [];
    for (let i = 0; i < repeats; i += 1) {
      const faces = [];
      for (let d = 0; d < cfg.count; d += 1) {
        const step = advance(rng, cfg.sides);
        rng = step.state;
        faces.push(step.face);
      }
      const record = registry.insert(faces);
      journal.record(record);
      lines.push(`ROLL ID=${record.id} D=${faces.join(",")} SUM=${record.sum} SCORE=${record.score}`);
      for (const alert of checkAlert(record)) {
        lines.push(alert);
      }
    }
    return { lines };
  }

  function evaluate(args) {
    if (!ready) {
      return { error: "ERR STATE", lines: [] };
    }
    if (registry.size() === 0) {
      return { error: "ERR EMPTY", lines: [] };
    }
    const parsed = collect(args, { id: EVAL_ID }, {});
    if (parsed.error) {
      return { error: parsed.error, lines: [] };
    }
    const rollId = parsed.values.id !== undefined ? parsed.values.id : journal.lastId();
    const record = registry.get(rollId);
    if (record === undefined) {
      return { error: "ERR NOT_FOUND", lines: [] };
    }
    const text = `EVAL ID=${record.id} SUM=${record.sum} MIN=${record.min} MAX=${record.max} ` +
      `DISTINCT=${record.distinct} STRAIGHT=${record.straight} UNIFORM=${record.uniform} SCORE=${record.score}`;
    return { lines: [text] };
  }

  function undo(args) {
    if (!ready) {
      return { error: "ERR STATE", lines: [] };
    }
    const parsed = collect(args, { n: REPEAT }, { n: 1 });
    if (parsed.error) {
      return { error: parsed.error, lines: [] };
    }
    const amount = parsed.values.n;
    if (amount > journal.depth()) {
      return { error: "ERR EMPTY", lines: [] };
    }
    journal.rollback(amount, registry);
    streak = 0;
    return { lines: [`UNDO N=${amount} LEFT=${registry.size()}`] };
  }

  function isReady() {
    return ready;
  }

  function getRegistry() {
    return registry;
  }

  return { init, roll, evaluate, undo, isReady, getRegistry };
}

module.exports = { createEngine };
