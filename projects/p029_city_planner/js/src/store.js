"use strict";

const { MAX_BUILDINGS } = require("./parser");

const ROAD_CODE = 4;

function makeCity(width, height, budget, tax) {
  const city = {
    w: width,
    h: height,
    budget: budget,
    tax: tax,
    tick: 0,
    nextId: 1,
    totalRev: 0,
    totalUpk: 0,
    buildings: [],
    grid: new Array(width * height).fill(0),
  };
  return city;
}

function cellOf(city, x, y) {
  if (x < 0 || y < 0 || x >= city.w || y >= city.h) {
    return -1;
  }
  return city.grid[y * city.w + x];
}

function findBuilding(city, bid) {
  for (let i = 0; i < city.buildings.length; i += 1) {
    if (city.buildings[i].id === bid) {
      return city.buildings[i];
    }
  }
  return null;
}

function placeBuilding(city, btype, x, y, level) {
  if (city.buildings.length >= MAX_BUILDINGS) {
    return null;
  }
  const item = { id: city.nextId, type: btype, x: x, y: y, level: level };
  city.nextId = city.nextId + 1;
  city.buildings.push(item);
  city.grid[y * city.w + x] = item.id;
  return item;
}

function removeBuilding(city, bid) {
  const item = findBuilding(city, bid);
  if (item === null) {
    return null;
  }
  city.grid[item.y * city.w + item.x] = 0;
  const kept = [];
  for (let i = 0; i < city.buildings.length; i += 1) {
    if (city.buildings[i].id !== bid) {
      kept.push(city.buildings[i]);
    }
  }
  city.buildings = kept;
  return item;
}

function cloneCity(city) {
  const copy = makeCity(city.w, city.h, city.budget, city.tax);
  copy.tick = city.tick;
  copy.nextId = city.nextId;
  copy.totalRev = city.totalRev;
  copy.totalUpk = city.totalUpk;
  copy.buildings = city.buildings.map((item) => Object.assign({}, item));
  copy.grid = city.grid.slice();
  return copy;
}

function restoreCity(city, snapshot) {
  city.w = snapshot.w;
  city.h = snapshot.h;
  city.budget = snapshot.budget;
  city.tax = snapshot.tax;
  city.tick = snapshot.tick;
  city.nextId = snapshot.nextId;
  city.totalRev = snapshot.totalRev;
  city.totalUpk = snapshot.totalUpk;
  city.buildings = snapshot.buildings.map((item) => Object.assign({}, item));
  city.grid = snapshot.grid.slice();
}

function headStep(city, dist, queue, idx, step) {
  if (dist[idx] >= 0) {
    return;
  }
  if (city.grid[idx] !== 0) {
    return;
  }
  dist[idx] = step;
  queue.push(idx);
}

function roadDistances(city) {
  const total = city.w * city.h;
  const dist = new Array(total).fill(-1);
  const queue = [];
  for (let i = 0; i < city.buildings.length; i += 1) {
    const item = city.buildings[i];
    if (item.type === ROAD_CODE) {
      const idx = item.y * city.w + item.x;
      dist[idx] = 0;
      queue.push(idx);
    }
  }
  let head = 0;
  while (head < queue.length) {
    const cur = queue[head];
    head = head + 1;
    const cx = cur % city.w;
    const cy = Math.floor(cur / city.w);
    const step = dist[cur] + 1;
    if (cx > 0) {
      headStep(city, dist, queue, cur - 1, step);
    }
    if (cx + 1 < city.w) {
      headStep(city, dist, queue, cur + 1, step);
    }
    if (cy > 0) {
      headStep(city, dist, queue, cur - city.w, step);
    }
    if (cy + 1 < city.h) {
      headStep(city, dist, queue, cur + city.w, step);
    }
  }
  return dist;
}

function buildingDistance(city, dist, item) {
  if (item.type === ROAD_CODE) {
    return 0;
  }
  const neighbours = [
    [item.x - 1, item.y], [item.x + 1, item.y],
    [item.x, item.y - 1], [item.x, item.y + 1],
  ];
  let best = -1;
  for (let i = 0; i < neighbours.length; i += 1) {
    const nx = neighbours[i][0];
    const ny = neighbours[i][1];
    if (nx < 0 || ny < 0 || nx >= city.w || ny >= city.h) {
      continue;
    }
    const value = dist[ny * city.w + nx];
    if (value < 0) {
      continue;
    }
    if (best < 0 || value < best) {
      best = value;
    }
  }
  if (best < 0) {
    return -1;
  }
  return best + 1;
}

module.exports = {
  ROAD_CODE, makeCity, cellOf, findBuilding, placeBuilding, removeBuilding,
  cloneCity, restoreCity, roadDistances, buildingDistance,
};
