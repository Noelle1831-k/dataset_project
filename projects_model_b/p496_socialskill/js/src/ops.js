"use strict";

const domain = require("./domain");
const { ProtocolError, parseInteger, validId, validName } = require("./lexer");

function resolveSkill(raw) {
  if (!domain.SKILLS.includes(raw)) throw new ProtocolError("VALUE");
  return raw;
}

function createOperationEngine(registry, journal) {
  function register(args) {
    const uid = validId(args.id);
    const name = validName(args.name);
    const focus = resolveSkill(args.focus);
    if (registry.has(uid)) throw new ProtocolError("EXISTS");
    journal.capture(registry);
    registry.add(domain.createUser(uid, name, focus));
    return ["OK REGISTER " + uid];
  }

  function practice(args) {
    const uid = validId(args.id);
    const skill = resolveSkill(args.skill);
    const points = parseInteger(args.points);
    if (points < 1 || points > 100) throw new ProtocolError("RANGE");
    const user = registry.get(uid);
    if (domain.totalPoints(user) + points > domain.MAX_TOTAL) throw new ProtocolError("LIMIT");
    journal.capture(registry);
    user.points[skill] += points;
    return ["OK PRACTICE " + uid + " " + skill + " " + points + " total=" + user.points[skill]];
  }

  function goal(args) {
    const uid = validId(args.id);
    const skill = resolveSkill(args.skill);
    const target = parseInteger(args.target);
    if (target < 1 || target > 1000) throw new ProtocolError("RANGE");
    const user = registry.get(uid);
    journal.capture(registry);
    user.goals[skill] = target;
    return ["OK GOAL " + uid + " " + skill + " " + target];
  }

  function rollback(args) {
    const raw = args.steps === undefined ? "1" : args.steps;
    const steps = parseInteger(raw);
    if (steps < 1 || steps > 50) throw new ProtocolError("RANGE");
    const restored = journal.rollback(registry, steps);
    return ["OK ROLLBACK " + restored];
  }

  return { registry, journal, register, practice, goal, rollback };
}

module.exports = { createOperationEngine, resolveSkill };
