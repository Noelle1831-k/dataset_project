"use strict";

const fs = require("fs");
const { LexError, checkKeys, decodeChoice, decodeId, decodeInt, optional, tokenize, requireKey } = require("./lexer");
const { SPORTS, isMade } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { FILTER_KEYS, METRICS, parseFilters, rankAthletes, select } = require("./search");
const { formatLeaderboard, formatReport, formatUpdate, summarize } = require("./metrics");

function handleRegister(engine, args) {
  // Handle REGISTER and echo the created athlete.
  const payload = engine.register(args);
  return {
    ok: true,
    lines: ["OK REGISTER id=" + payload.id + " name=" + payload.name + " sport=" + payload.sport],
    stop: false,
  };
}

function handleLog(engine, args) {
  // Handle LOG and echo the stored attempt.
  const payload = engine.log(args);
  return {
    ok: true,
    lines: ["OK LOG shot=" + payload.shot + " athlete=" + payload.athlete +
      " dist=" + payload.dist + " outcome=" + payload.outcome],
    stop: false,
  };
}

function handleUpdate(engine, args) {
  return { ok: true, lines: [formatUpdate(engine.update(args))], stop: false };
}

function handleRemove(engine, args) {
  // Handle REMOVE and echo the freed shot id.
  const payload = engine.remove(args);
  return {
    ok: true,
    lines: ["OK REMOVE shot=" + payload.shot + " athlete=" + payload.athlete],
    stop: false,
  };
}

function handleRollback(engine, args) {
  // Handle ROLLBACK with post-restore aggregate counts.
  const payload = engine.rollback(args);
  return {
    ok: true,
    lines: ["OK ROLLBACK steps=" + payload.steps + " shots=" + payload.shots +
      " athletes=" + payload.athletes],
    stop: false,
  };
}

function handleReport(engine, args) {
  // Handle filtered REPORT rollups for one athlete.
  checkKeys(args, ["athlete"].concat(FILTER_KEYS));
  const athleteId = decodeId(requireKey(args, "athlete"));
  const athlete = engine.registry.getAthlete(athleteId);
  if (athlete === undefined) {
    throw new LexError("NO_ATHLETE");
  }
  const filterArgs = Object.create(null);
  for (const key of Object.keys(args)) {
    if (key !== "athlete") {
      filterArgs[key] = args[key];
    }
  }
  const filters = parseFilters(filterArgs);
  const shots = select(engine.registry.shotsFor(athleteId), filters);
  const stats = summarize(shots);
  return {
    ok: true,
    lines: [formatReport(athlete, stats, engine.alertFor(athleteId))],
    stop: false,
  };
}

function handleLeaderboard(engine, args) {
  // Handle LEADERBOARD ranking over the optional sport pool.
  checkKeys(args, ["metric", "top", "sport"]);
  const metric = decodeChoice(requireKey(args, "metric"), METRICS);
  const rawTop = optional(args, "top");
  const top = decodeInt(rawTop === undefined ? "3" : rawTop, 1, 50);
  let sport = optional(args, "sport");
  if (sport !== undefined) {
    sport = decodeChoice(sport, SPORTS);
  }
  const entries = [];
  for (const athlete of engine.registry.allAthletes()) {
    if (sport !== undefined && athlete.sport !== sport) {
      continue;
    }
    const shots = engine.registry.shotsFor(athlete.athleteId);
    if (shots.length === 0) {
      continue;
    }
    let made = 0;
    for (const shot of shots) {
      if (isMade(shot)) {
        made += 1;
      }
    }
    entries.push({
      athleteId: athlete.athleteId,
      name: athlete.name,
      sport: athlete.sport,
      attempts: shots.length,
      made,
      accBps: Math.floor((made * 10000) / shots.length),
    });
  }
  const ranked = rankAthletes(entries, metric).slice(0, top);
  return { ok: true, lines: formatLeaderboard(metric, ranked), stop: false };
}

const ROUTES = {
  REGISTER: handleRegister,
  LOG: handleLog,
  UPDATE: handleUpdate,
  REMOVE: handleRemove,
  ROLLBACK: handleRollback,
  REPORT: handleReport,
  LEADERBOARD: handleLeaderboard,
};

function createSession() {
  // One engine instance owning the registry, journal and operations.
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);

  function handle(line) {
    // Decode and route one line, returning a structured result.
    if (line.trim() === "") {
      return { ok: true, lines: [], stop: false };
    }
    let parsed;
    try {
      parsed = tokenize(line);
    } catch (err) {
      return { ok: false, lines: ["ERR " + err.code], stop: false };
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      return { ok: true, lines: [], stop: true };
    }
    const handler = ROUTES[parsed.command];
    if (handler === undefined) {
      return { ok: false, lines: ["ERR UNKNOWN_CMD"], stop: false };
    }
    try {
      return handler(engine, parsed.args);
    } catch (err) {
      if (err instanceof LexError) {
        return { ok: false, lines: ["ERR " + err.code], stop: false };
      }
      throw err;
    }
  }

  return { handle, engine };
}

function main() {
  // Read commands until EOF or EXIT, always returning status 0.
  const session = createSession();
  const source = fs.readFileSync(0, "utf8");
  const rows = source.split("\n");
  let stop = false;
  for (let index = 0; index < rows.length && !stop; index += 1) {
    const result = session.handle(rows[index]);
    for (const line of result.lines) {
      console.log(line);
    }
    stop = result.stop;
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { createSession, main };
