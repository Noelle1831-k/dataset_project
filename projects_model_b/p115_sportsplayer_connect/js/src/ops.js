"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const search = require("./search");
const metrics = require("./metrics");

function createOperationEngine(registry, journal) {
  function execute(tokens) {
    if (tokens.length === 0) {
      return { lines: [], stop: false };
    }
    const cmd = tokens[0].toUpperCase();
    if (cmd === "EXIT" || cmd === "QUIT") {
      return { lines: [], stop: true };
    }
    const route = {
      REGISTER: register,
      UPDATE: update,
      REMOVE: remove,
      MATCH: match,
      FILTER: filter,
      ROLLBACK: rollback,
      INSPECT: inspect,
      STATS: stats
    };
    const handler = route[cmd];
    if (handler === undefined) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    return { lines: handler(tokens.slice(1)), stop: false };
  }

  function register(args) {
    const decoded = domain.decodeAthlete(args);
    if (decoded.error !== undefined) {
      return ["ERR " + decoded.error];
    }
    if (registry.get(decoded.athlete.id) !== undefined) {
      return ["ERR EXISTS"];
    }
    journal.record(registry.snapshot());
    registry.add(decoded.athlete);
    return [`OK REGISTER ${decoded.athlete.id} ${decoded.athlete.name} ` +
      `${decoded.athlete.sport} ${decoded.athlete.skill} ${decoded.athlete.avail}`];
  }

  function update(args) {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const aid = lexer.parseInteger(args[0], 1, 9999);
    const pair = lexer.parseAssignment(args[1]);
    if (aid === undefined || pair === undefined) {
      return ["ERR ARG"];
    }
    const athlete = registry.get(aid);
    if (athlete === undefined) {
      return ["ERR NOT_FOUND"];
    }
    const candidate = domain.copyAthlete(athlete);
    const error = domain.applyField(candidate, pair.field, pair.value);
    if (error !== undefined) {
      return ["ERR " + error];
    }
    journal.record(registry.snapshot());
    athlete.name = candidate.name;
    athlete.sport = candidate.sport;
    athlete.skill = candidate.skill;
    athlete.avail = candidate.avail;
    return [`OK UPDATE ${aid} ${pair.field}=${pair.value}`];
  }

  function remove(args) {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const aid = lexer.parseInteger(args[0], 1, 9999);
    if (aid === undefined) {
      return ["ERR ARG"];
    }
    if (registry.get(aid) === undefined) {
      return ["ERR NOT_FOUND"];
    }
    journal.record(registry.snapshot());
    registry.remove(aid);
    return [`OK REMOVE ${aid}`];
  }

  function match(args) {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const aid = lexer.parseInteger(args[0], 1, 9999);
    if (aid === undefined) {
      return ["ERR ARG"];
    }
    const subject = registry.get(aid);
    if (subject === undefined) {
      return ["ERR NOT_FOUND"];
    }
    const result = search.bestPartner(registry, subject);
    if (result.partner === undefined) {
      return ["ERR EMPTY"];
    }
    const score = Math.max(0, 1000 - 40 * result.skillGap - 8 * result.availGap);
    journal.record(registry.snapshot());
    subject.matches += 1;
    result.partner.matches += 1;
    return [`MATCH ${subject.id} ${result.partner.id} ` +
      `avail_gap=${result.availGap} skill_gap=${result.skillGap} score=${score}`];
  }

  function filter(args) {
    const result = search.filterRows(registry, args);
    if (result.error !== undefined) {
      return ["ERR " + result.error];
    }
    const lines = [`FILTER ${result.rows.length}`];
    for (const athlete of result.rows) {
      lines.push(`ROW ${athlete.id} ${athlete.name} ${athlete.sport} ` +
        `${athlete.skill} ${athlete.avail} ${athlete.matches}`);
    }
    return lines;
  }

  function rollback(args) {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const steps = lexer.parseInteger(args[0], 1, 1000);
    if (steps === undefined) {
      return ["ERR ARG"];
    }
    const error = journal.rollback(registry, steps);
    if (error !== undefined) {
      return ["ERR " + error];
    }
    return [`ROLLBACK ${steps} ${journal.size()}`];
  }

  function inspect(args) {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const aid = lexer.parseInteger(args[0], 1, 9999);
    if (aid === undefined) {
      return ["ERR ARG"];
    }
    const athlete = registry.get(aid);
    if (athlete === undefined) {
      return ["ERR NOT_FOUND"];
    }
    return [domain.athleteLine(athlete)];
  }

  function stats(args) {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return metrics.renderStats(registry);
  }

  return { execute };
}

module.exports = { createOperationEngine };
