"use strict";

class Ship {
  constructor(shipId, planet, attack, hull, fuel) {
    this.id = shipId;
    this.planet = planet;
    this.attack = attack;
    this.hull = hull;
    this.fuel = fuel;
    this.kills = 0;
    this.alive = 1;
  }
}

class GameState {
  constructor(planets) {
    this.planetCount = planets;
    this.ships = [];
    this.initialized = true;
  }

  capacity() {
    return this.planetCount * 8;
  }

  clone() {
    const copy = new GameState(this.planetCount);
    copy.ships = this.ships.map((ship) => {
      const item = new Ship(ship.id, ship.planet, ship.attack, ship.hull, ship.fuel);
      item.kills = ship.kills;
      item.alive = ship.alive;
      return item;
    });
    return copy;
  }
}

function createState(planetCount) {
  return new GameState(planetCount);
}

function planetValue(planet, planetCount) {
  if (planetCount <= 0) {
    return 0;
  }
  return ((planet * planet + 3 * planet + 7) % 11) + 1;
}

function findShip(state, shipId) {
  for (const ship of state.ships) {
    if (ship.id === shipId) {
      return ship;
    }
  }
  return null;
}

function aliveCount(state) {
  let total = 0;
  for (const ship of state.ships) {
    if (ship.alive === 1) {
      total += 1;
    }
  }
  return total;
}

function addShip(state, ship) {
  state.ships.push(ship);
}

function shipIdsAt(state, planet) {
  const ids = [];
  for (const ship of state.ships) {
    if (ship.alive === 1 && ship.planet === planet) {
      ids.push(ship.id);
    }
  }
  return ids.sort((a, b) => a - b);
}

module.exports = {
  Ship,
  GameState,
  createState,
  planetValue,
  findShip,
  aliveCount,
  addShip,
  shipIdsAt,
};
