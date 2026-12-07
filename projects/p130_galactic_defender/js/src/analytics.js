"use strict";

function medianAttack(values) {
  if (values.length === 0) {
    return 0;
  }
  const data = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(data.length / 2);
  if (data.length % 2 === 1) {
    return data[middle];
  }
  return Math.floor((data[middle - 1] + data[middle]) / 2);
}

function computeStats(state) {
  const ships = state.ships.length;
  let alive = 0;
  let totalAttack = 0;
  let totalHull = 0;
  let totalFuel = 0;
  let totalKills = 0;
  const attacks = [];
  const planetScores = new Array(state.planetCount + 1).fill(0);
  for (const ship of state.ships) {
    if (ship.alive !== 1) {
      continue;
    }
    alive += 1;
    totalAttack += ship.attack;
    totalHull += ship.hull;
    totalFuel += ship.fuel;
    totalKills += ship.kills;
    attacks.push(ship.attack);
    planetScores[ship.planet] += ship.attack;
  }
  let meanAttack = 0;
  if (alive > 0) {
    meanAttack = Math.floor(totalAttack / alive);
  }
  let bestPlanet = 0;
  let bestScore = 0;
  let planet = 1;
  while (planet <= state.planetCount) {
    if (planetScores[planet] > bestScore) {
      bestScore = planetScores[planet];
      bestPlanet = planet;
    }
    planet += 1;
  }
  return {
    ships,
    alive,
    totalAttack,
    totalHull,
    totalFuel,
    kills: totalKills,
    meanAttack,
    medianAttack: medianAttack(attacks),
    bestPlanet,
    bestScore,
  };
}

module.exports = { medianAttack, computeStats };
