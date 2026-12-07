const history = require("./history");
const store = require("./store");

const ATTACK_RANGE = 5;

function distance(a, b) {
  let dx = a.x - b.x;
  let dy = a.y - b.y;
  if (dx < 0) {
    dx = -dx;
  }
  if (dy < 0) {
    dy = -dy;
  }
  return dx > dy ? dx : dy;
}

function retaliate(state) {
  const ship = state.ship;
  let incoming = 0;
  for (const entity of state.entities) {
    if (entity.kind !== "E" || entity.hp <= 0 || entity.threat <= 0) {
      continue;
    }
    if (distance(entity, ship) > ATTACK_RANGE) {
      continue;
    }
    const hit = entity.threat;
    incoming += hit;
    const absorbed = ship.shield < hit ? ship.shield : hit;
    ship.shield -= absorbed;
    ship.hull -= hit - absorbed;
    if (ship.hull < 0) {
      ship.hull = 0;
    }
  }
  state.damage += incoming;
}

function advance(state) {
  state.tick += 1;
  retaliate(state);
}

function initGame(hull, energy, shieldValue, laser) {
  return store.makeState(hull, energy, shieldValue, laser);
}

function spawn(state, kind, entityId, xValue, yValue, hp, threat) {
  if (store.shipDown(state)) {
    return "SHIP_DOWN";
  }
  if (store.findIndex(state, entityId) >= 0) {
    return "DUP";
  }
  if (kind === "E") {
    if (hp < 1 || hp > 100 || threat < 0 || threat > 20) {
      return "DOMAIN";
    }
  } else if (kind === "O") {
    if (hp < 1 || hp > 20 || threat !== 0) {
      return "DOMAIN";
    }
  } else if (hp < 1 || hp > 10 || threat < 1 || threat > 3) {
    return "DOMAIN";
  }
  if (state.entities.length >= store.MAX_ENTITIES) {
    return "CAP";
  }
  history.push(state);
  store.addEntity(state, kind, entityId, xValue, yValue, hp, threat);
  return null;
}

function fire(state, entityId, power) {
  if (store.shipDown(state)) {
    return { err: "SHIP_DOWN" };
  }
  const index = store.findIndex(state, entityId);
  if (index < 0) {
    return { err: "NO_TARGET" };
  }
  const target = state.entities[index];
  if (target.kind !== "E") {
    return { err: "NO_TARGET" };
  }
  const cost = power * 2;
  if (state.ship.energy < cost) {
    return { err: "ENERGY" };
  }
  history.push(state);
  state.ship.energy -= cost;
  const damage = state.ship.laser * power + 2;
  target.hp -= damage;
  const killed = target.hp <= 0;
  if (killed) {
    state.score += target.max_hp * 5 + target.threat * 10 + state.tick;
    state.kills += 1;
    store.removeIndex(state, index);
  }
  advance(state);
  return { id: entityId, damage: damage, hp: killed ? 0 : target.hp, killed: killed };
}

function move(state, dx, dy) {
  if (store.shipDown(state)) {
    return { err: "SHIP_DOWN" };
  }
  const ship = state.ship;
  const nx = ship.x + dx;
  const ny = ship.y + dy;
  if (nx < -100 || nx > 100 || ny < -100 || ny > 100) {
    return { err: "BOUNDS" };
  }
  const occupant = store.findAt(state, nx, ny);
  if (occupant !== null && occupant.kind !== "P") {
    return { err: "BLOCKED" };
  }
  history.push(state);
  let collected = null;
  if (occupant !== null) {
    collected = occupant.id;
    const amount = occupant.hp;
    const mode = occupant.threat;
    if (mode === 1) {
      ship.laser = Math.min(store.LASER_CAP, ship.laser + amount);
    } else if (mode === 2) {
      ship.shield = Math.min(store.SHIELD_CAP, ship.shield + amount);
    } else {
      ship.energy = Math.min(ship.max_energy, ship.energy + amount);
    }
    state.score += amount * 5;
    store.removeIndex(state, store.findIndex(state, collected));
  }
  ship.x = nx;
  ship.y = ny;
  advance(state);
  return { collected: collected, x: nx, y: ny };
}

function raiseShield(state, amount) {
  if (store.shipDown(state)) {
    return "SHIP_DOWN";
  }
  const ship = state.ship;
  if (ship.shield + amount > store.SHIELD_CAP) {
    return "CAP";
  }
  if (ship.energy < amount * 2) {
    return "ENERGY";
  }
  history.push(state);
  ship.energy -= amount * 2;
  ship.shield += amount;
  advance(state);
  return null;
}

module.exports = { ATTACK_RANGE, distance, initGame, spawn, fire, move, raiseShield };
