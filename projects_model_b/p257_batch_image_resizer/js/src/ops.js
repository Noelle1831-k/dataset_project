"use strict";

const { buildRecord, computeResize, MAX_DIM } = require("./domain");
const { createJournal } = require("./journal");
const { FORMATS, MODES, decodeEnum, decodeInt, validId } = require("./lexer");
const { renderReport } = require("./metrics");
const { createRegistry } = require("./registry");
const { filterRecords, leaderboard } = require("./search");

const ERR_SYNTAX = "ERR BAD_SYNTAX";
const ERR_ARG = "ERR BAD_ARG";
const ERR_DUP = "ERR DUP_ID";
const ERR_MISSING = "ERR NOT_FOUND";
const ERR_RANGE = "ERR RANGE";

function createEngine() {
  const repo = createRegistry();
  const journal = createJournal();

  function register(tokens) {
    if (tokens.length !== 6 || !validId(tokens[1])) {
      return ERR_ARG;
    }
    const width = decodeInt(tokens[2], 1, MAX_DIM);
    const height = decodeInt(tokens[3], 1, MAX_DIM);
    const fmt = decodeEnum(tokens[4], FORMATS);
    const mode = decodeEnum(tokens[5], MODES);
    if (width === null || height === null || fmt === null || mode === null) {
      return ERR_ARG;
    }
    if (repo.get(tokens[1]) !== undefined) {
      return ERR_DUP;
    }
    const record = buildRecord(tokens[1], width, height, fmt, mode);
    if (record === null) {
      return ERR_ARG;
    }
    journal.record("REGISTER", repo);
    repo.add(record);
    return "OK REGISTER " + tokens[1];
  }

  function resize(tokens) {
    if (tokens.length !== 4) {
      return ERR_SYNTAX;
    }
    const record = repo.get(tokens[1]);
    if (record === undefined) {
      return ERR_MISSING;
    }
    const targetW = decodeInt(tokens[2], 1, MAX_DIM);
    const targetH = decodeInt(tokens[3], 1, MAX_DIM);
    if (targetW === null || targetH === null) {
      return ERR_ARG;
    }
    const [outW, outH] = computeResize(record, targetW, targetH);
    journal.record("RESIZE", repo);
    record.outW = outW;
    record.outH = outH;
    record.resized = true;
    return "OK RESIZE " + record.ident + " " + outW + " " + outH;
  }

  function remove(tokens) {
    if (tokens.length !== 2) {
      return ERR_SYNTAX;
    }
    if (repo.get(tokens[1]) === undefined) {
      return ERR_MISSING;
    }
    journal.record("REMOVE", repo);
    repo.remove(tokens[1]);
    return "OK REMOVE " + tokens[1];
  }

  function rollback(tokens) {
    if (tokens.length !== 2) {
      return ERR_SYNTAX;
    }
    const steps = decodeInt(tokens[1], 0, 512);
    if (steps === null) {
      return ERR_ARG;
    }
    if (!journal.rewind(repo, steps)) {
      return ERR_RANGE;
    }
    return "OK ROLLBACK " + steps;
  }

  function filterJobs(tokens) {
    if (tokens.length !== 4) {
      return ERR_SYNTAX;
    }
    const fmt = decodeEnum(tokens[1], FORMATS.concat(["ANY"]));
    const minW = decodeInt(tokens[2], 0, MAX_DIM);
    const minH = decodeInt(tokens[3], 0, MAX_DIM);
    if (fmt === null || minW === null || minH === null) {
      return ERR_ARG;
    }
    const rows = filterRecords(repo.values(), fmt, minW, minH);
    const body = rows.map((row) => " " + row.ident).join("");
    return "OK FILTER " + rows.length + body;
  }

  function rank(tokens) {
    if (tokens.length !== 2) {
      return ERR_SYNTAX;
    }
    const limit = decodeInt(tokens[1], 1, 100);
    if (limit === null) {
      return ERR_ARG;
    }
    const rows = leaderboard(repo.values(), limit);
    const body = rows.map((row) => " " + row.ident + ":" + recordArea(row)).join("");
    return "OK LEADERBOARD " + rows.length + body;
  }

  function report(tokens) {
    if (tokens.length !== 1) {
      return ERR_SYNTAX;
    }
    return renderReport(repo.values(), repo.resizedCount());
  }

  const handlers = {
    REGISTER: register, RESIZE: resize, REMOVE: remove, ROLLBACK: rollback,
    FILTER: filterJobs, LEADERBOARD: rank, REPORT: report
  };

  function execute(tokens) {
    if (tokens.length === 0) {
      return "";
    }
    const handler = handlers[tokens[0]];
    if (handler === undefined) {
      return "ERR UNKNOWN_CMD";
    }
    try {
      return handler(tokens);
    } catch (error) {
      return ERR_ARG;
    }
  }

  return { execute };
}

function recordArea(record) {
  const width = record.resized ? record.outW : record.width;
  const height = record.resized ? record.outH : record.height;
  return width * height;
}

module.exports = { createEngine };
