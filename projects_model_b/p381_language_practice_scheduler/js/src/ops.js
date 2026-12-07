"use strict";

const domain = require("./domain");
const { createJournal } = require("./journal");
const lex = require("./lexer");
const { createRegistry } = require("./registry");

function createOperationEngine(registry, journal) {
  const reg = registry === undefined ? createRegistry() : registry;
  const log = journal === undefined ? createJournal() : journal;

  function register(tokens) {
    lex.requireArity(tokens, 6);
    const sid = lex.decodeInt(tokens[1], 1, domain.MAX_ID);
    const lang = lex.decodeIdent(tokens[2]);
    const skill = lex.decodeSkill(tokens[3], domain.SKILLS);
    const minutes = lex.decodeInt(tokens[4], domain.MIN_PLAN, domain.MAX_PLAN);
    const difficulty = lex.decodeInt(tokens[5], 1, 5);
    const session = domain.createSession(sid, lang, skill, minutes, difficulty);
    reg.add(session);
    log.recordRegister(session.sid);
    return ["OK id=" + session.sid + " status=" + session.status];
  }

  function recordPractice(tokens) {
    lex.requireArity(tokens, 4);
    const sid = lex.decodeInt(tokens[1], 1, domain.MAX_ID);
    const minutes = lex.decodeInt(tokens[2], 1, domain.MAX_PLAN);
    const score = lex.decodeInt(tokens[3], 0, 10000);
    const session = reg.require(sid);
    log.recordLog(domain.copySession(session));
    domain.applyLog(session, minutes, score);
    return ["OK id=" + session.sid + " logs=" + session.logs
      + " total=" + session.actual + " score=" + session.score
      + " pace=" + domain.paceBps(session)
      + " overrun=" + domain.isOverrun(session)];
  }

  function remove(tokens) {
    lex.requireArity(tokens, 2);
    const sid = lex.decodeInt(tokens[1], 1, domain.MAX_ID);
    const session = reg.require(sid);
    log.recordRemove(domain.copySession(session));
    reg.remove(sid);
    return ["OK removed=" + sid + " remaining=" + reg.count()];
  }

  return { registry: reg, journal: log, register, log: recordPractice, remove };
}

module.exports = { createOperationEngine };
