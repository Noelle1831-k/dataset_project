"use strict";

// Object-table command router and stdin -> stdout loop.

const fs = require("fs");

const { DOMAINS, INSTRUMENTS, DomainError } = require("./domain");
const { createJournal } = require("./journal");
const {
  LexError,
  splitLine,
  decodeInt,
  decodeId,
  decodeKeyword,
  expectArity,
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createEngine } = require("./ops");
const { filterSessions, leaderboard } = require("./search");
const { formatScanRow, formatRankRow, formatStats } = require("./metrics");

const CALIBRATION_HIGH = 10000;
const RANK_LIMIT = 20;
const EXIT_VERBS = ["EXIT", "QUIT"];

function createCli() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);

  function handleRegister(tokens) {
    expectArity(tokens, 5);
    const sid = decodeId(tokens[1]);
    const domain = decodeKeyword(tokens[2], DOMAINS, "BAD_DOMAIN");
    const instrument = decodeKeyword(tokens[3], INSTRUMENTS, "BAD_INSTRUMENT");
    const calibration = decodeInt(tokens[4], 0, CALIBRATION_HIGH, "RANGE");
    return engine.register(sid, domain, instrument, calibration);
  }

  function handleMeasure(tokens) {
    expectArity(tokens, 3);
    const sid = decodeId(tokens[1]);
    const value = decodeInt(tokens[2], -1000, 1000, "RANGE");
    return engine.measure(sid, value);
  }

  function handleAmend(tokens) {
    expectArity(tokens, 4);
    const sid = decodeId(tokens[1]);
    const index = decodeInt(tokens[2], 1, 12, "RANGE");
    const value = decodeInt(tokens[3], -1000, 1000, "RANGE");
    return engine.amend(sid, index, value);
  }

  function handleDiscard(tokens) {
    expectArity(tokens, 2);
    return engine.discard(decodeId(tokens[1]));
  }

  function handleRollback(tokens) {
    expectArity(tokens, 2);
    const steps = decodeInt(tokens[1], 1, 256, "RANGE");
    return engine.rollback(steps);
  }

  function handleScan(tokens) {
    expectArity(tokens, 4);
    const domain = decodeKeyword(tokens[1], DOMAINS, "BAD_DOMAIN");
    const low = decodeInt(tokens[2], 0, CALIBRATION_HIGH, "RANGE");
    const high = decodeInt(tokens[3], 0, CALIBRATION_HIGH, "RANGE");
    if (low > high) {
      throw new LexError("RANGE", "window");
    }
    const rows = filterSessions(registry, domain, low, high);
    const lines = ["SCAN " + String(rows.length)];
    for (const session of rows) {
      lines.push(formatScanRow(session));
    }
    return lines;
  }

  function handleRank(tokens) {
    expectArity(tokens, 2);
    const limit = decodeInt(tokens[1], 1, RANK_LIMIT, "RANGE");
    const rows = leaderboard(registry, limit);
    const lines = ["RANK " + String(rows.length)];
    let position = 1;
    for (const session of rows) {
      lines.push(formatRankRow(position, session));
      position += 1;
    }
    return lines;
  }

  function handleStats(tokens) {
    expectArity(tokens, 1);
    return formatStats(registry);
  }

  const table = {
    REGISTER: handleRegister,
    MEASURE: handleMeasure,
    AMEND: handleAmend,
    DISCARD: handleDiscard,
    ROLLBACK: handleRollback,
    SCAN: handleScan,
    RANK: handleRank,
    STATS: handleStats,
  };

  function handleLine(raw) {
    const tokens = splitLine(raw);
    if (tokens.length === 0) {
      return { ok: true, lines: [], stop: false };
    }
    const verb = tokens[0].toUpperCase();
    if (EXIT_VERBS.includes(verb)) {
      return { ok: true, lines: [], stop: true };
    }
    const handler = table[verb];
    if (handler === undefined) {
      return { ok: false, lines: ["ERR UNKNOWN_CMD"], stop: false };
    }
    try {
      return { ok: true, lines: handler(tokens), stop: false };
    } catch (err) {
      if (err instanceof LexError || err instanceof DomainError) {
        return { ok: false, lines: ["ERR " + err.code], stop: false };
      }
      throw err;
    }
  }

  return { handleLine, registry };
}

function run(input) {
  const cli = createCli();
  const rows = input.split("\n");
  let index = 0;
  while (index < rows.length) {
    const result = cli.handleLine(rows[index]);
    index += 1;
    if (result.lines.length > 0) {
      process.stdout.write(result.lines.join("\n") + "\n");
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run(fs.readFileSync(0, "utf8"));
}

module.exports = { createCli, run };
