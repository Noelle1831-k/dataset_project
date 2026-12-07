"use strict";

const domain = require("./domain");
const journalActions = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");

function isNumericField(field) {
  return field === "orbit" || field === "mass" || field === "hazard";
}

function createEngine(registry, journal) {
  function register(args) {
    if (args.length !== 6) {
      return ["ERR SYNTAX"];
    }
    let body;
    try {
      body = domain.buildBody(args);
    } catch (err) {
      return [err.code || "ERR SYNTAX"];
    }
    if (!registry.add(body)) {
      return ["ERR DUP_ID"];
    }
    journal.record(journalActions.ADD, body.bodyId, null, body);
    return ["OK REGISTERED " + body.bodyId + " " + registry.count()];
  }

  function update(args) {
    if (args.length !== 3) {
      return ["ERR SYNTAX"];
    }
    let bodyId;
    try {
      bodyId = lexer.decodeId(args[0]);
    } catch (err) {
      return [err.code];
    }
    const current = registry.get(bodyId);
    if (current === undefined) {
      return ["ERR NOT_FOUND"];
    }
    let field;
    let value;
    try {
      field = domain.decodeField(args[1]);
      value = domain.decodeFieldValue(field, args[2]);
    } catch (err) {
      return [err.code];
    }
    const updated = current.copyWith(field, value);
    registry.replace(updated);
    journal.record(journalActions.MODIFY, bodyId, current, updated);
    const rendered = isNumericField(field) ? String(value) : value;
    return ["OK UPDATED " + bodyId + " " + field + "=" + rendered];
  }

  function remove(args) {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    let bodyId;
    try {
      bodyId = lexer.decodeId(args[0]);
    } catch (err) {
      return [err.code];
    }
    const body = registry.remove(bodyId);
    if (body === null) {
      return ["ERR NOT_FOUND"];
    }
    journal.record(journalActions.DELETE, bodyId, body, null);
    return ["OK REMOVED " + bodyId + " " + registry.count()];
  }

  function probe(args) {
    if (args.length < 1) {
      return ["ERR SYNTAX"];
    }
    if (args.length > 4) {
      return ["ERR BAD_ARG"];
    }
    const lines = [];
    for (let i = 0; i < args.length; i += 1) {
      let bodyId;
      try {
        bodyId = lexer.decodeId(args[i]);
      } catch (err) {
        lines.push("ERR BAD_ID");
        continue;
      }
      const body = registry.get(bodyId);
      if (body === undefined) {
        lines.push("ERR NOT_FOUND " + bodyId);
      } else {
        lines.push(body.line());
      }
    }
    return lines;
  }

  function quiz(args) {
    if (args.length !== 3) {
      return ["ERR SYNTAX"];
    }
    let bodyId;
    let hits;
    let total;
    try {
      bodyId = lexer.decodeId(args[0]);
      hits = lexer.decodeInt(args[1], 0, 1000);
      total = lexer.decodeInt(args[2], 1, 1000);
    } catch (err) {
      return [err.code];
    }
    if (hits > total) {
      return ["ERR BAD_ARG"];
    }
    if (registry.get(bodyId) === undefined) {
      return ["ERR NOT_FOUND"];
    }
    const bp = Math.floor((hits * 10000 + Math.floor(total / 2)) / total);
    return ["QUIZ " + bodyId + " " + bp + " " + metrics.gradeFor(bp)];
  }

  function rollback(args) {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    let steps;
    try {
      steps = lexer.decodeInt(args[0], 1, 100);
    } catch (err) {
      return [err.code];
    }
    const remaining = journal.rollback(registry, steps);
    if (remaining === null) {
      return ["ERR EMPTY"];
    }
    return ["OK ROLLBACK " + remaining + " " + registry.count()];
  }

  function report(args) {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return [metrics.renderReport(registry)];
  }

  function inspect(args) {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    let bodyId;
    try {
      bodyId = lexer.decodeId(args[0]);
    } catch (err) {
      return [err.code];
    }
    const body = registry.get(bodyId);
    if (body === undefined) {
      return ["ERR NOT_FOUND"];
    }
    return [body.line(), "HIST " + journal.revisionsFor(bodyId),
      "SCORE " + body.score()];
  }

  return { registry, journal, register, update, remove, probe, quiz, rollback, report, inspect };
}

module.exports = { createEngine };
