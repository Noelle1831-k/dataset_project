"use strict";

function shipScore(ship) {
  return ship.kills * 1000 + ship.attack * 10 + ship.hull;
}

function rankShips(state) {
  const entries = [];
  for (const ship of state.ships) {
    if (ship.alive !== 1) {
      continue;
    }
    entries.push({
      id: ship.id,
      planet: ship.planet,
      kills: ship.kills,
      attack: ship.attack,
      hull: ship.hull,
      score: shipScore(ship),
    });
  }
  entries.sort((left, right) => {
    if (left.kills !== right.kills) {
      return right.kills - left.kills;
    }
    if (left.attack !== right.attack) {
      return right.attack - left.attack;
    }
    if (left.hull !== right.hull) {
      return right.hull - left.hull;
    }
    return left.id - right.id;
  });
  return entries;
}

function topShipIds(state, count) {
  const ranked = rankShips(state);
  const ids = [];
  let index = 0;
  while (index < count && index < ranked.length) {
    ids.push(ranked[index].id);
    index += 1;
  }
  return ids;
}

module.exports = { shipScore, rankShips, topShipIds };
