"use strict";

const query = require("./query");

const HOT_BPS = 9000;

function medianOccupancy(rooms) {
  if (rooms.length === 0) {
    return 0;
  }
  const values = rooms.map((room) => room.occupancy);
  values.sort((a, b) => a - b);
  const slot = Math.floor((values.length - 1) / 2);
  return values[slot];
}

function hotCount(rooms) {
  let hot = 0;
  for (let i = 0; i < rooms.length; i += 1) {
    if (rooms[i].bps() >= HOT_BPS) {
      hot += 1;
    }
  }
  return hot;
}

function totalArea(rooms) {
  let area = 0;
  for (let i = 0; i < rooms.length; i += 1) {
    area += rooms[i].area;
  }
  return area;
}

function statsLine(store) {
  const rooms = store.rooms();
  const agg = query.aggregate(rooms);
  const area = totalArea(rooms);
  const count = rooms.length;
  let mean = 0;
  if (count > 0) {
    mean = Math.floor((agg.occupancy * 10000) / count);
  }
  const median = medianOccupancy(rooms);
  const hot = hotCount(rooms);
  const idle = agg.capacity - agg.occupancy;
  return "STATS rooms=" + count
    + " cap=" + agg.capacity
    + " occ=" + agg.occupancy
    + " area=" + area
    + " util=" + agg.bps
    + " mean_occ=" + mean
    + " median_occ=" + median
    + " hot=" + hot
    + " idle=" + idle;
}

module.exports = { HOT_BPS, medianOccupancy, hotCount, totalArea, statsLine };
