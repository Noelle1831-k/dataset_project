const { parseBounded, validToken } = require("./parser");
const { addHero, getHero, heroCount, makeHero } = require("./store");

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function addCommand(store, history, tokens) {
  if (tokens.length !== 5) {
    return "ERR ARG";
  }
  const id = tokens[1];
  const name = tokens[2];
  if (!validToken(id) || !validToken(name)) {
    return "ERR ARG";
  }
  const power = parseBounded(tokens[3], 0, 9999);
  if (power.code !== null) {
    return "ERR " + power.code;
  }
  const energy = parseBounded(tokens[4], 0, 999);
  if (energy.code !== null) {
    return "ERR " + energy.code;
  }
  if (getHero(store, id) !== null) {
    return "ERR DUP";
  }
  if (heroCount(store) >= 256) {
    return "ERR FULL";
  }
  history.record(store);
  addHero(store, makeHero(id, name, power.value, energy.value));
  return "OK ADD " + id;
}

function trainingValues(hero, tokens) {
  if (tokens.length !== 4) {
    return { error: "ERR ARG" };
  }
  if (!validToken(tokens[1])) {
    return { error: "ERR ARG" };
  }
  const dp = parseBounded(tokens[2], -999, 999);
  if (dp.code !== null) {
    return { error: "ERR " + dp.code };
  }
  const de = parseBounded(tokens[3], -999, 999);
  if (de.code !== null) {
    return { error: "ERR " + de.code };
  }
  const power = hero.power + dp.value;
  const energy = hero.energy + de.value;
  if (!inRange(power, 0, 9999) || !inRange(energy, 0, 999)) {
    return { error: "ERR RANGE" };
  }
  return { power, energy, error: null };
}

function trainCommand(store, history, tokens) {
  if (tokens.length < 2 || !validToken(tokens[1])) {
    return "ERR ARG";
  }
  const hero = getHero(store, tokens[1]);
  if (hero === null) {
    return "ERR NO_HERO";
  }
  if (!hero.active) {
    return "ERR INACTIVE";
  }
  const values = trainingValues(hero, tokens);
  if (values.error !== null) {
    return values.error;
  }
  history.record(store);
  hero.power = values.power;
  hero.energy = values.energy;
  return "OK TRAIN " + hero.id + " " + hero.power + " " + hero.energy;
}

function comboCount(energy) {
  let combo = 0;
  let remaining = energy;
  while (combo < 5 && remaining >= 10) {
    combo += 1;
    remaining -= 10;
  }
  return combo;
}

function knockout(hero) {
  if (hero.losses >= 3 && hero.active) {
    hero.active = false;
    return " KO " + hero.id;
  }
  return "";
}

function fightCommand(store, history, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG";
  }
  const attacker = validToken(tokens[1]) ? getHero(store, tokens[1]) : null;
  const defender = validToken(tokens[2]) ? getHero(store, tokens[2]) : null;
  if (attacker === null || defender === null) {
    return "ERR NO_HERO";
  }
  if (attacker.id === defender.id) {
    return "ERR SAME_HERO";
  }
  if (!attacker.active || !defender.active) {
    return "ERR INACTIVE";
  }
  if (attacker.energy <= 0 || defender.energy <= 0) {
    return "ERR EXHAUSTED";
  }
  const combo = comboCount(attacker.energy);
  const strike = attacker.power * 10 + attacker.energy * 3 + combo * 40 + attacker.streak * 30;
  const guard = defender.power * 8 + defender.energy * 2 + 120;
  history.record(store);
  let damage;
  let winner;
  if (strike > guard) {
    const margin = strike - guard;
    damage = Math.floor(margin / 10) + combo * 5 + 1;
    attacker.wins += 1;
    attacker.streak += 1;
    attacker.score += damage + attacker.streak * 2;
    attacker.energy -= Math.min(attacker.energy, 10 + combo * 2);
    defender.losses += 1;
    defender.streak = 0;
    defender.energy -= Math.min(defender.energy, Math.floor(damage / 2));
    winner = attacker;
  } else {
    const margin = guard - strike;
    damage = Math.floor(margin / 10) + combo * 3 + 1;
    defender.wins += 1;
    defender.streak += 1;
    defender.score += damage + defender.streak * 2;
    defender.energy -= Math.min(defender.energy, 8 + combo * 2);
    attacker.losses += 1;
    attacker.streak = 0;
    attacker.energy -= Math.min(attacker.energy, Math.floor(damage / 3));
    winner = defender;
  }
  const suffix = winner === attacker ? knockout(defender) : knockout(attacker);
  return "OK FIGHT " + winner.id + " " + damage + " " +
    attacker.energy + " " + defender.energy + suffix;
}

module.exports = { inRange, addCommand, trainingValues, trainCommand, fightCommand };
