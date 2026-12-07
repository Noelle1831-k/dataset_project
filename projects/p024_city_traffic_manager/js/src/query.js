"use strict";

const parser = require("./parser");

function roadView(road) {
  return "ROAD " + road.id + " " + road.src + " " + road.dst + " " +
    road.cap + " " + road.demand + " " + road.cost + " " +
    road.queue + " " + road.flow + " " + road.moved;
}

function matching(city, node, minQueue) {
  const picked = [];
  for (const road of city.roads) {
    let keep = true;
    if (node !== null && road.src !== node) {
      keep = false;
    }
    if (road.queue < minQueue) {
      keep = false;
    }
    if (keep) {
      picked.push(road);
    }
  }
  return picked;
}

function congestionBp(road) {
  return parser.floorDiv(road.queue * 10000, road.cap);
}

function cmdQuery(city, tokens) {
  if (!parser.hasArity(tokens, 1)) {
    return ["ERR ARG"];
  }
  const roadId = tokens[1];
  if (!parser.isName(roadId)) {
    return ["ERR ARG"];
  }
  const road = city.road(roadId);
  if (road === null) {
    return ["ERR NOENT"];
  }
  return [roadView(road)];
}

module.exports = { roadView, matching, congestionBp, cmdQuery };
