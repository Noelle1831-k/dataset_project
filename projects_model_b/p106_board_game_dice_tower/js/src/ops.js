"use strict";

const {
  MAX_DICE, MAX_SEED, MAX_SIDES, createConfig, buildRoll, rollCsv, validFace,
} = require("./domain");
const { createJournal } = require("./journal");
const { ParseError, decodeInt, decodeName } = require("./lexer");
const { computeStats, statsLine } = require("./metrics");
const { createRegistry } = require("./registry");
const { filterRolls, rankRolls } = require("./search");

function sameKeys(fields, wanted) {
  const actual = Object.keys(fields);
  if (actual.length !== wanted.length) {
    return false;
  }
  return wanted.every((key) => Object.prototype.hasOwnProperty.call(fields, key));
}

function isSubset(fields, allowed) {
  return Object.keys(fields).every((key) => allowed.includes(key));
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const state = { sequence: 0, nextRoll: 1 };

  function requireState() {
    if (!registry.initialized()) {
      throw new ParseError("STATE");
    }
  }

  function opInit(fields) {
    if (!sameKeys(fields, ["tower", "dice", "sides", "seed"])) {
      throw new ParseError("ARG");
    }
    const tower = decodeName(fields.tower);
    const dice = decodeInt(fields.dice, 1, MAX_DICE);
    const sides = decodeInt(fields.sides, 2, MAX_SIDES);
    const seed = decodeInt(fields.seed, 0, MAX_SEED);
    registry.reset(createConfig(tower, dice, sides, seed));
    journal.clear();
    state.sequence = 0;
    state.nextRoll = 1;
    return `OK INIT tower=${tower} dice=${dice} sides=${sides} seed=${seed}`;
  }

  function opRoll(fields) {
    if (!sameKeys(fields, ["player"])) {
      throw new ParseError("ARG");
    }
    const player = decodeName(fields.player);
    requireState();
    journal.record(registry, state.sequence, state.nextRoll);
    state.sequence += 1;
    const playerId = registry.playerId(player);
    const roll = buildRoll(
      registry.state.config, state.nextRoll, player, playerId, state.sequence,
    );
    registry.add(roll);
    state.nextRoll += 1;
    return `ROLL id=${roll.rollId} player=${player} dice=${rollCsv(roll)} total=${roll.total} best=${roll.best}`;
  }

  function opInspect(fields) {
    if (!sameKeys(fields, ["id"])) {
      throw new ParseError("ARG");
    }
    const rollId = decodeInt(fields.id, 1, 1000000);
    requireState();
    const roll = registry.get(rollId);
    if (roll === undefined) {
      throw new ParseError("NOT_FOUND");
    }
    return `INSPECT id=${roll.rollId} player=${roll.player} dice=${rollCsv(roll)} total=${roll.total} best=${roll.best}`;
  }

  function opFilter(fields) {
    if (!isSubset(fields, ["player", "min_total", "max_total", "face"])) {
      throw new ParseError("ARG");
    }
    requireState();
    const player = fields.player === undefined ? null : decodeName(fields.player);
    const minimum = decodeInt(fields.min_total ?? "0", 0, 1000000);
    const maximum = decodeInt(fields.max_total ?? "1000000", 0, 1000000);
    if (minimum > maximum) {
      throw new ParseError("RANGE");
    }
    let face = null;
    if (fields.face !== undefined) {
      face = decodeInt(fields.face, 1, registry.state.config.sides);
      if (!validFace(face, registry.state.config.sides)) {
        throw new ParseError("RANGE");
      }
    }
    const chosen = filterRolls(registry.allRolls(), player, minimum, maximum, face);
    const ids = chosen.length ? chosen.map((roll) => roll.rollId).join(",") : "-";
    return `FILTER count=${chosen.length} ids=${ids}`;
  }

  function opLeaderboard(fields) {
    if (!sameKeys(fields, ["top"])) {
      throw new ParseError("ARG");
    }
    const top = decodeInt(fields.top, 1, 10);
    requireState();
    const ranked = rankRolls(registry.allRolls(), top);
    if (ranked.length === 0) {
      return "LEADERBOARD empty";
    }
    return ranked.map((roll, index) => (
      `RANK ${index + 1} id=${roll.rollId} player=${roll.player} total=${roll.total} best=${roll.best}`
    )).join("\n");
  }

  function opUndo(fields) {
    if (!sameKeys(fields, ["n"])) {
      throw new ParseError("ARG");
    }
    const count = decodeInt(fields.n, 1, 4);
    requireState();
    const active = registry.activeCount();
    if (active === 0) {
      throw new ParseError("EMPTY");
    }
    if (count > active) {
      throw new ParseError("RANGE");
    }
    const replay = journal.rollback(count, registry);
    state.sequence = replay.sequence;
    state.nextRoll = replay.nextRoll;
    return `UNDO removed=${replay.removed} active=${registry.activeCount()}`;
  }

  function opStats(fields) {
    if (Object.keys(fields).length > 0) {
      throw new ParseError("ARG");
    }
    requireState();
    return statsLine(computeStats(registry.allRolls()));
  }

  return { opInit, opRoll, opInspect, opFilter, opLeaderboard, opUndo, opStats };
}

module.exports = { createEngine, sameKeys, isSubset };
