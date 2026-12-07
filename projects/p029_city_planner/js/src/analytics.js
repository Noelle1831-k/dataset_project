"use strict";

const { TYPE_NAMES, UPKEEP, joinFields } = require("./parser");
const { buildingDistance, roadDistances } = require("./store");

const ROAD_CODE = 4;
const SERVED_RANGE = 4;

function typeLabel(code) {
  if (code < 0 || code >= TYPE_NAMES.length) {
    return "NONE";
  }
  return TYPE_NAMES[code];
}

function upkeepOf(item) {
  return UPKEEP[item.type] * item.level;
}

function unitOutputs(item, served) {
  const level = item.level;
  const btype = item.type;
  if (btype === 0) {
    return [served === 1 ? 8 * level : 2 * level, 0, 0, 0];
  }
  if (btype === 1) {
    return [0, served === 1 ? 5 * level : level, 0, 0];
  }
  if (btype === 2) {
    return [0, served === 1 ? 7 * level : 2 * level, 0, 3 * level];
  }
  if (btype === 3) {
    return [0, 0, served === 1 ? 4 * level : level, 0];
  }
  return [0, 0, 0, 0];
}

function contribution(item, served) {
  const outs = unitOutputs(item, served);
  const btype = item.type;
  if (btype === 0) {
    return outs[0] * 3;
  }
  if (btype === 1) {
    return outs[1] * 4;
  }
  if (btype === 2) {
    return outs[1] * 4 - outs[3];
  }
  if (btype === 3) {
    return outs[2] * 5;
  }
  return 1;
}

function clampPercent(value) {
  if (value < 0) {
    return 0;
  }
  if (value > 100) {
    return 100;
  }
  return value;
}

function metrics(city, dist) {
  let pop = 0;
  let jobs = 0;
  let park = 0;
  let pollution = 0;
  let upkeep = 0;
  for (let i = 0; i < city.buildings.length; i += 1) {
    const item = city.buildings[i];
    const distance = buildingDistance(city, dist, item);
    const served = distance >= 0 && distance <= SERVED_RANGE ? 1 : 0;
    const outs = unitOutputs(item, served);
    pop = pop + outs[0];
    jobs = jobs + outs[1];
    park = park + outs[2];
    pollution = pollution + outs[3];
    upkeep = upkeep + upkeepOf(item);
  }
  const employed = pop < jobs ? pop : jobs;
  const unemp = pop === 0 ? 0 : Math.floor((pop - employed) * 10000 / pop);
  const happy = clampPercent(50 + park - pollution - Math.floor(unemp / 200));
  const revenue = Math.floor(pop * city.tax / 1000);
  return { pop, jobs, emp: employed, happy, rev: revenue, upk: upkeep, park, pol: pollution };
}

function cityScore(pop, jobs, happy, budget) {
  return pop * 3 + jobs * 2 + happy * 10 + Math.floor(budget / 10);
}

function doStats(city, dist) {
  const active = dist === null ? roadDistances(city) : dist;
  const values = metrics(city, active);
  const counts = [0, 0, 0, 0, 0];
  for (let i = 0; i < city.buildings.length; i += 1) {
    const btype = city.buildings[i].type;
    counts[btype] = counts[btype] + 1;
  }
  const score = cityScore(values.pop, values.jobs, values.happy, city.budget);
  const fields = [
    "STATS", "TICK", city.tick, "BLD", city.buildings.length,
    "RES", counts[0], "COM", counts[1], "IND", counts[2],
    "PARK", counts[3], "ROAD", counts[4],
    "POP", values.pop, "JOBS", values.jobs, "HAP", values.happy,
    "BUDGET", city.budget, "TAX", city.tax, "REV", city.totalRev,
    "UPK", city.totalUpk, "SCORE", score,
  ];
  return joinFields(fields);
}

module.exports = {
  SERVED_RANGE, typeLabel, upkeepOf, unitOutputs, contribution, clampPercent,
  metrics, cityScore, doStats,
};
