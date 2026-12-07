const analytics = require("./analytics");
const ranking = require("./ranking");

function entityDistance(entity, state) {
  return ranking.chebyshev(entity.x, entity.y, state.ship.x, state.ship.y);
}

function queryState(state) {
  return [analytics.stateLine(state)];
}

function queryList(state) {
  const entities = state.entities.slice().sort((a, b) => {
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
  const lines = ["LIST " + entities.length];
  for (const entity of entities) {
    lines.push("ENTITY " + entity.id + " " + entity.kind +
      " x=" + entity.x + " y=" + entity.y +
      " hp=" + entity.hp + " maxhp=" + entity.max_hp +
      " threat=" + entity.threat + " dist=" + entityDistance(entity, state));
  }
  return lines;
}

function queryRank(state) {
  const selected = ranking.topEnemies(state, 5);
  const lines = ["RANK " + selected.length];
  let position = 1;
  for (const entity of selected) {
    lines.push("R " + position + " " + entity.id +
      " threat=" + entity.threat + " hp=" + entity.hp +
      " dist=" + entityDistance(entity, state));
    position += 1;
  }
  return lines;
}

function queryNear(state, xValue, yValue, radius) {
  const hits = [];
  for (const entity of state.entities) {
    const distance = ranking.chebyshev(entity.x, entity.y, xValue, yValue);
    if (distance <= radius) {
      hits.push({ distance: distance, id: entity.id, entity: entity });
    }
  }
  hits.sort((a, b) => {
    if (a.distance !== b.distance) {
      return a.distance - b.distance;
    }
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
  const lines = ["NEAR " + hits.length];
  for (const hit of hits) {
    lines.push("N " + hit.entity.id + " " + hit.entity.kind +
      " dist=" + hit.distance + " hp=" + hit.entity.hp);
  }
  return lines;
}

function queryStats(state) {
  return [analytics.statsLine(state)];
}

module.exports = { queryState, queryList, queryRank, queryNear, queryStats };
