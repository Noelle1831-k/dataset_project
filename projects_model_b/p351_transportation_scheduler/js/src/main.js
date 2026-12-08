"use strict";

const fs = require("fs");
const {
  ProtocolError, tokenizeLine, parsePairs, parseIntStrict, parseToken,
  requireExact, optionalKeys,
} = require("./lexer");
const { MODES, REGISTER_KEYS } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { filterTrips, planBest } = require("./search");
const { formatFilter, formatPlan, formatReport } = require("./metrics");

function filterArgs(pairs) {
  optionalKeys(pairs, ["mode", "origin", "destination", "max_duration", "max_cost"]);
  const criteria = {};
  if (pairs.mode !== undefined) {
    if (!MODES.includes(pairs.mode)) {
      throw new ProtocolError("ERR BAD_ARG");
    }
    criteria.mode = pairs.mode;
  }
  for (const key of ["origin", "destination"]) {
    if (pairs[key] !== undefined) {
      criteria[key] = parseToken(pairs[key]);
    }
  }
  if (pairs.max_duration !== undefined) {
    criteria.max_duration = parseIntStrict(pairs.max_duration, 1, 10000);
  }
  if (pairs.max_cost !== undefined) {
    criteria.max_cost = parseIntStrict(pairs.max_cost, 0, 10000000);
  }
  return criteria;
}

function planArgs(pairs) {
  requireExact(pairs, ["origin", "destination", "max_duration", "budget_cents"]);
  return {
    origin: parseToken(pairs.origin),
    destination: parseToken(pairs.destination),
    maxDuration: parseIntStrict(pairs.max_duration, 1, 10000),
    budget: parseIntStrict(pairs.budget_cents, 0, 10000000),
  };
}

function dispatch(engine, command, tokens) {
  const pairs = parsePairs(tokens);
  switch (command) {
    case "REGISTER":
      requireExact(pairs, REGISTER_KEYS);
      return [`OK REGISTER ${engine.register(pairs)}`];
    case "UPDATE":
      optionalKeys(pairs, ["id", "mode", "duration_min", "cost_cents", "seats"]);
      return [`OK UPDATE ${engine.update(pairs)}`];
    case "REMOVE":
      requireExact(pairs, ["id"]);
      return [`OK REMOVE ${engine.remove(pairs)}`];
    case "ROLLBACK":
      requireExact(pairs, ["steps"]);
      return [`OK ROLLBACK ${engine.rollback(pairs)}`];
    case "FILTER": {
      const selected = filterTrips(engine.registry.allTrips(), filterArgs(pairs));
      return formatFilter(selected);
    }
    case "PLAN": {
      const args = planArgs(pairs);
      const best = planBest(
        engine.registry.allTrips(), args.origin, args.destination,
        args.maxDuration, args.budget,
      );
      if (best === null) {
        throw new ProtocolError("ERR NO_PLAN");
      }
      return formatPlan(best.trip, best.score);
    }
    case "REPORT": {
      optionalKeys(pairs, ["mode"]);
      let trips = engine.registry.allTrips();
      if (pairs.mode !== undefined) {
        if (!MODES.includes(pairs.mode)) {
          throw new ProtocolError("ERR BAD_ARG");
        }
        trips = trips.filter((trip) => trip.mode === pairs.mode);
      }
      return formatReport(trips);
    }
    default:
      throw new ProtocolError("ERR UNKNOWN_CMD");
  }
}

function main() {
  const registry = createRegistry();
  const engine = createOperations(registry, createJournal());
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split(/\r?\n/)) {
    if (!line.trim()) {
      continue;
    }
    const tokens = tokenizeLine(line);
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      return 0;
    }
    try {
      const output = dispatch(engine, command, tokens.slice(1));
      process.stdout.write(output.join("\n") + "\n");
    } catch (error) {
      if (error instanceof ProtocolError) {
        process.stdout.write(error.code + "\n");
      } else {
        process.stdout.write("ERR BAD_ARG\n");
      }
    }
  }
  return 0;
}

process.exitCode = main();
