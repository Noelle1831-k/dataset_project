"use strict";

const { DomainError, TICK_MIN, TICK_MAX, ANGLE_MIN, ANGLE_MAX, buildAthlete } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { decodeInt, decodeName, decodeWord, parseLine } = require("./lexer");
const metrics = require("./metrics");

function createEngine() {
  const engine = {
    repo: createRegistry(),
    journal: createJournal(),

    register(args) {
      const aid = decodeName(args[0], 16);
      const sport = decodeWord(args[1]);
      engine.applyRegister(aid, sport, true);
      return [`OK REGISTER id=${aid} sport=${sport}`];
    },

    capture(args) {
      const aid = decodeName(args[0], 16);
      const tick = decodeInt(args[1], TICK_MIN, TICK_MAX);
      const joint = decodeWord(args[2]);
      const angle = decodeInt(args[3], ANGLE_MIN, ANGLE_MAX);
      const accuracy = engine.applyCapture(aid, tick, joint, angle, true);
      return [`OK CAPTURE id=${aid} tick=${tick} joint=${joint} angle=${angle} accuracy=${accuracy}`];
    },

    evaluate(args) {
      const aid = decodeName(args[0], 16);
      const athlete = engine.repo.get(aid);
      return [metrics.renderEval(aid, metrics.evaluateMetrics(athlete))];
    },

    report(args) {
      const aid = decodeName(args[0], 16);
      const athlete = engine.repo.get(aid);
      return [metrics.renderReport(aid, metrics.evaluateMetrics(athlete))];
    },

    applyRegister(aid, sport, record) {
      const athlete = buildAthlete(aid, sport);
      engine.repo.add(athlete);
      if (record) {
        engine.journal.record("REGISTER", [aid, sport]);
      }
      return athlete;
    },

    applyCapture(aid, tick, joint, angle, record) {
      const athlete = engine.repo.get(aid);
      const accuracy = engine.repo.storeSample(athlete, tick, joint, angle);
      if (record) {
        engine.journal.record("CAPTURE", [aid, String(tick), joint, String(angle)]);
      }
      return accuracy;
    },

    rollback(args) {
      const depth = decodeInt(args[0], 1, TICK_MAX);
      const remaining = engine.journal.truncate(depth);
      engine.rebuild();
      return [`OK ROLLBACK undone=${depth} seq=${remaining}`];
    },

    rebuild() {
      engine.repo = createRegistry();
      const entries = engine.journal.snapshot();
      for (let i = 0; i < entries.length; i += 1) {
        const parsed = parseLine(entries[i]);
        engine.replay(parsed.command, parsed.args);
      }
    },

    replay(command, args) {
      if (command === "REGISTER") {
        engine.applyRegister(decodeName(args[0], 16), decodeWord(args[1]), false);
      } else if (command === "CAPTURE") {
        engine.applyCapture(
          decodeName(args[0], 16),
          decodeInt(args[1], TICK_MIN, TICK_MAX),
          decodeWord(args[2]),
          decodeInt(args[3], ANGLE_MIN, ANGLE_MAX),
          false,
        );
      } else {
        throw new DomainError("UNKNOWN_CMD");
      }
    },
  };
  return engine;
}

module.exports = { createEngine };
