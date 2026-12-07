"use strict";

const { SIDE_ORD, TYPE_ORD, opposing } = require("./domain");
const { snapshot } = require("./domain");

const WEATHER_SHOT = { CLEAR: 60, RAIN: -40, WIND: -20 };
const WEATHER_PASS = { CLEAR: 40, RAIN: -90, WIND: -60 };

function seededRoll(seed, tick, sideOrd, typeOrd) {
  const base = (Math.abs(seed) % 1000) * 245;
  const step = (tick % 1000) * 345;
  return (base + step + sideOrd * 7 + typeOrd * 13) % 1000;
}

function shotChance(match, side) {
  let venueBonus = 0;
  if (match.venue === "HOME" && side === "home") {
    venueBonus = 30;
  }
  if (match.venue === "AWAY" && side === "away") {
    venueBonus = 30;
  }
  return 180 + WEATHER_SHOT[match.weather] + venueBonus;
}

function createOperationEngine(journal) {
  function shot(match, side, roll) {
    const stats = match.stats[side];
    const chance = shotChance(match, side);
    stats.shots += 1;
    if (roll < chance) {
      stats.goals += 1;
      stats.ontarget += 1;
      match.score[side] += 1;
      return "GOAL";
    }
    if (roll < chance + 250) {
      stats.ontarget += 1;
      return "SAVED";
    }
    return "OFF";
  }

  function pass(match, side, roll) {
    const stats = match.stats[side];
    stats.passes += 1;
    const threshold = 700 + WEATHER_PASS[match.weather];
    if (roll < threshold) {
      stats.completed += 1;
      return "COMPLETE";
    }
    return "INTERCEPTED";
  }

  function press(match, side, roll) {
    const stats = match.stats[side];
    stats.presses += 1;
    if (roll < 421) {
      stats.turnovers += 1;
      return "TAKEN";
    }
    return "BEATEN";
  }

  function foul(match, side, roll) {
    const stats = match.stats[side];
    stats.fouls += 1;
    if (roll < 81) {
      stats.red += 1;
      return "RED";
    }
    if (roll < 301) {
      stats.yellow += 1;
      return "YELLOW";
    }
    return "PLAYON";
  }

  function resolve(match, side, kind) {
    journal.push(match.mid, snapshot(match));
    match.tick += 1;
    const roll = seededRoll(match.seed, match.tick, SIDE_ORD[side], TYPE_ORD[kind]);
    let result;
    if (kind === "shot") {
      result = shot(match, side, roll);
    } else if (kind === "pass") {
      result = pass(match, side, roll);
    } else if (kind === "press") {
      result = press(match, side, roll);
    } else {
      result = foul(match, side, roll);
    }
    match.events.push(`${match.tick}:${side}:${kind}:${result}`);
    return result;
  }

  function undo(match, count) {
    return journal.rollback(match, count);
  }

  return { resolve, undo };
}

function pressureIndex(match, side) {
  const stats = match.stats[side];
  const cards = stats.yellow + 2 * stats.red;
  if (stats.fouls === 0) {
    return 0;
  }
  return Math.min(10000, Math.floor(cards * 10000 / stats.fouls));
}

function mirror(match, side) {
  return opposing(side);
}

module.exports = {
  WEATHER_SHOT, WEATHER_PASS, seededRoll, shotChance,
  createOperationEngine, pressureIndex, mirror,
};
