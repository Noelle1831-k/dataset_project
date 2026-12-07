const MAX_ENTITIES = 64;
const MAX_HISTORY = 64;
const SHIELD_CAP = 50;
const LASER_CAP = 10;

function makeState(hull, energy, shieldValue, laser) {
  return {
    ship: {
      hull: hull,
      max_hull: hull,
      energy: energy,
      max_energy: energy,
      shield: shieldValue,
      laser: laser,
      x: 0,
      y: 0,
    },
    tick: 0,
    score: 0,
    kills: 0,
    damage: 0,
    entities: [],
    history: [],
  };
}

function findIndex(state, entityId) {
  for (let index = 0; index < state.entities.length; index += 1) {
    if (state.entities[index].id === entityId) {
      return index;
    }
  }
  return -1;
}

function findAt(state, xValue, yValue) {
  for (const entity of state.entities) {
    if (entity.x === xValue && entity.y === yValue) {
      return entity;
    }
  }
  return null;
}

function addEntity(state, kind, entityId, xValue, yValue, hp, threat) {
  if (state.entities.length >= MAX_ENTITIES) {
    return false;
  }
  state.entities.push({
    id: entityId,
    kind: kind,
    x: xValue,
    y: yValue,
    hp: hp,
    max_hp: hp,
    threat: threat,
  });
  return true;
}

function removeIndex(state, index) {
  if (index >= 0 && index < state.entities.length) {
    state.entities.splice(index, 1);
    return true;
  }
  return false;
}

function countKind(state, kind) {
  let total = 0;
  for (const entity of state.entities) {
    if (entity.kind === kind) {
      total += 1;
    }
  }
  return total;
}

function shipDown(state) {
  return state.ship.hull <= 0;
}

module.exports = {
  MAX_ENTITIES,
  MAX_HISTORY,
  SHIELD_CAP,
  LASER_CAP,
  makeState,
  findIndex,
  findAt,
  addEntity,
  removeIndex,
  countKind,
  shipDown,
};
