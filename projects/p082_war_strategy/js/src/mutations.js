const history = require("./history");
const analytics = require("./analytics");
const { error, ok } = require("./parser");
const { adjacent, validTid } = require("./store");

const RECRUIT_COST = 5;
const DEVELOP_BASE = 40;
const MAX_LEVEL = 3;
const ATTACK_POWER = 3;
const DEFENCE_POWER = 2;
const FORTIFICATION = 10;
const NEUTRAL_GROWTH = 2;

function recruit(game, tid, units) {
  if (!validTid(game, tid)) {
    return error("BAD_TERRITORY");
  }
  if (units <= 0 || units > 100000) {
    return error("BAD_UNITS");
  }
  const territory = game.terr[tid - 1];
  if (territory.owner !== 1) {
    return error("NOT_OWNED");
  }
  const cost = units * RECRUIT_COST;
  if (cost > game.gold) {
    return error("INSUFFICIENT_GOLD");
  }
  history.record(game, "RECRUIT");
  game.gold -= cost;
  territory.garrison += units;
  return ok("RECRUIT", tid, units, "gold=" + game.gold);
}

function develop(game, tid) {
  if (!validTid(game, tid)) {
    return error("BAD_TERRITORY");
  }
  const territory = game.terr[tid - 1];
  if (territory.owner !== 1) {
    return error("NOT_OWNED");
  }
  if (territory.level >= MAX_LEVEL) {
    return error("MAX_LEVEL");
  }
  const cost = (territory.level + 1) * DEVELOP_BASE;
  if (cost > game.gold) {
    return error("INSUFFICIENT_GOLD");
  }
  history.record(game, "DEVELOP");
  game.gold -= cost;
  territory.level += 1;
  territory.value += 10;
  return ok("DEVELOP", tid, "level=" + territory.level, "gold=" + game.gold);
}

function move(game, src, dst, units) {
  if (!validTid(game, src) || !validTid(game, dst)) {
    return error("BAD_TERRITORY");
  }
  if (units <= 0 || units > 100000) {
    return error("BAD_UNITS");
  }
  const source = game.terr[src - 1];
  const target = game.terr[dst - 1];
  if (source.owner !== 1 || target.owner !== 1) {
    return error("NOT_OWNED");
  }
  if (!adjacent(game, src, dst)) {
    return error("NOT_ADJACENT");
  }
  if (source.garrison < units) {
    return error("INSUFFICIENT_UNITS");
  }
  history.record(game, "MOVE");
  source.garrison -= units;
  target.garrison += units;
  return ok("MOVE", src, dst, units);
}

function attack(game, src, dst, units) {
  if (!validTid(game, src) || !validTid(game, dst)) {
    return error("BAD_TERRITORY");
  }
  if (units <= 0 || units > 100000) {
    return error("BAD_UNITS");
  }
  const source = game.terr[src - 1];
  const target = game.terr[dst - 1];
  if (source.owner !== 1) {
    return error("NOT_OWNED");
  }
  if (!adjacent(game, src, dst)) {
    return error("NOT_ADJACENT");
  }
  if (target.owner === 1) {
    return error("ALREADY_OWNED");
  }
  if (source.garrison < units) {
    return error("INSUFFICIENT_UNITS");
  }
  history.record(game, "ATTACK");
  source.garrison -= units;
  const defence = target.garrison * DEFENCE_POWER + FORTIFICATION;
  if (units * ATTACK_POWER >= defence) {
    let survivors = units - Math.floor((defence + ATTACK_POWER - 1) / ATTACK_POWER);
    if (survivors < 0) {
      survivors = 0;
    }
    target.owner = 1;
    target.garrison = survivors;
    return ok("ATTACK", dst, "CAPTURED", "garrison=" + survivors, "gold=" + game.gold);
  }
  const dealt = Math.floor((units * ATTACK_POWER) / DEFENCE_POWER);
  let remaining = target.garrison - dealt;
  if (remaining < 0) {
    remaining = 0;
  }
  target.garrison = remaining;
  return ok("ATTACK", dst, "REPELLED", "lost=" + units, "enemy=" + remaining);
}

function step(game) {
  const income = analytics.incomeOf(game);
  history.record(game, "STEP");
  game.gold += income;
  for (const territory of game.terr) {
    if (territory.owner === 0) {
      territory.garrison += NEUTRAL_GROWTH;
    }
  }
  game.turn += 1;
  return ok("STEP", "turn=" + game.turn, "gold=" + game.gold, "income=" + income);
}

module.exports = { recruit, develop, move, attack, step, RECRUIT_COST, MAX_LEVEL };
