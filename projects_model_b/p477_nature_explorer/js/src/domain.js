"use strict";

const { isId, toInt, pickEnum, hasExactKeys } = require("./lexer");

const KINDS = ["animal", "plant"];
const HABITATS = ["desert", "forest", "grassland", "pond", "reef", "tundra"];
const WEATHERS = ["cloudy", "foggy", "rainy", "sunny"];

const MAX_SPECIES = 1024;
const MAX_OBS = 2048;
const MAX_JOURNAL = 2048;
const MAX_LEADERBOARD = 50;

const COUNT_LOW = 1;
const COUNT_HIGH = 99;
const CONF_LOW = 0;
const CONF_HIGH = 100;
const RARITY_LOW = 1;
const RARITY_HIGH = 5;
const RARE_RARITY = 4;

function scorePoints(rarity, count, conf) {
  return Math.floor((rarity * count * conf) / 100);
}

function makeSpecies(kv) {
  if (!hasExactKeys(kv, ["sid", "name", "kind", "habitat", "rarity"])) {
    return null;
  }
  if (!isId(kv.sid) || !isId(kv.name)) {
    return null;
  }
  const kind = pickEnum(kv.kind, KINDS);
  const habitat = pickEnum(kv.habitat, HABITATS);
  if (kind === null || habitat === null) {
    return null;
  }
  const rarity = toInt(kv.rarity, RARITY_LOW, RARITY_HIGH);
  if (!rarity.ok) {
    return null;
  }
  return {
    sid: kv.sid,
    name: kv.name,
    kind: kind,
    habitat: habitat,
    rarity: rarity.value,
  };
}

function makeObservation(kv, species) {
  if (!hasExactKeys(kv, ["oid", "sid", "count", "conf", "weather"])) {
    return null;
  }
  if (!isId(kv.oid) || species === undefined || species === null) {
    return null;
  }
  const weather = pickEnum(kv.weather, WEATHERS);
  if (weather === null) {
    return null;
  }
  const count = toInt(kv.count, COUNT_LOW, COUNT_HIGH);
  const conf = toInt(kv.conf, CONF_LOW, CONF_HIGH);
  if (!count.ok || !conf.ok) {
    return null;
  }
  return {
    oid: kv.oid,
    sid: species.sid,
    count: count.value,
    conf: conf.value,
    weather: weather,
    points: scorePoints(species.rarity, count.value, conf.value),
  };
}

function cloneObservation(obs) {
  return {
    oid: obs.oid,
    sid: obs.sid,
    count: obs.count,
    conf: obs.conf,
    weather: obs.weather,
    points: obs.points,
  };
}

module.exports = {
  KINDS: KINDS,
  HABITATS: HABITATS,
  WEATHERS: WEATHERS,
  MAX_SPECIES: MAX_SPECIES,
  MAX_OBS: MAX_OBS,
  MAX_JOURNAL: MAX_JOURNAL,
  MAX_LEADERBOARD: MAX_LEADERBOARD,
  COUNT_LOW: COUNT_LOW,
  COUNT_HIGH: COUNT_HIGH,
  CONF_LOW: CONF_LOW,
  CONF_HIGH: CONF_HIGH,
  RARITY_LOW: RARITY_LOW,
  RARITY_HIGH: RARITY_HIGH,
  RARE_RARITY: RARE_RARITY,
  scorePoints: scorePoints,
  makeSpecies: makeSpecies,
  makeObservation: makeObservation,
  cloneObservation: cloneObservation,
};
