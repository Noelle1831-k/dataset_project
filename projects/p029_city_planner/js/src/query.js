"use strict";

const analytics = require("./analytics");
const {
  formatErr, joinFields, parseIntStrict, parseType, TYPE_NAMES,
} = require("./parser");
const { buildingDistance, roadDistances } = require("./store");

function selectByType(city, btype) {
  const picked = [];
  for (let i = 0; i < city.buildings.length; i += 1) {
    const item = city.buildings[i];
    if (btype < 0 || item.type === btype) {
      picked.push(item);
    }
  }
  picked.sort((left, right) => left.id - right.id);
  return picked;
}

function buildingLine(city, dist, item) {
  const distance = buildingDistance(city, dist, item);
  const served = distance >= 0 && distance <= analytics.SERVED_RANGE ? 1 : 0;
  const outs = analytics.unitOutputs(item, served);
  const value = analytics.contribution(item, served);
  const fields = [
    "B", item.id, analytics.typeLabel(item.type), item.x, item.y,
    "L" + String(item.level), "DIST", distance, "SERVED", served,
    "POP", outs[0], "JOBS", outs[1], "UPK", analytics.upkeepOf(item),
    "VAL", value,
  ];
  return joinFields(fields);
}

function doQuery(city, tokens) {
  if (tokens.length !== 1) {
    return formatErr("ARGS");
  }
  const bid = parseIntStrict(tokens[0]);
  if (bid === null) {
    return formatErr("ARGS");
  }
  let target = null;
  for (let i = 0; i < city.buildings.length; i += 1) {
    if (city.buildings[i].id === bid) {
      target = city.buildings[i];
      break;
    }
  }
  if (target === null) {
    return formatErr("NOENT");
  }
  return buildingLine(city, roadDistances(city), target);
}

function doList(city, tokens) {
  if (tokens.length !== 1) {
    return formatErr("ARGS");
  }
  const btype = parseType(tokens[0]);
  if (btype < 0) {
    return formatErr("TYPE");
  }
  const picked = selectByType(city, btype);
  const fields = ["LIST", TYPE_NAMES[btype], picked.length];
  let index = 0;
  while (index < picked.length) {
    fields.push(picked[index].id);
    index = index + 1;
  }
  return joinFields(fields);
}

module.exports = { selectByType, buildingLine, doQuery, doList };
