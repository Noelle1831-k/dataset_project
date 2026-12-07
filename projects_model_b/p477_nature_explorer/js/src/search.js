"use strict";

const { hasOwn, hasOnlyKeys, toInt, pickEnum } = require("./lexer");
const { HABITATS, KINDS, CONF_LOW, CONF_HIGH } = require("./domain");

const REPORT_KEYS = ["habitat", "kind", "min_conf", "max_conf"];
const RANK_KEYS = ["habitat", "kind"];

function parseFilters(kv, allowed) {
  const keys = allowed === undefined ? REPORT_KEYS : allowed;
  const filters = { habitat: null, kind: null, min_conf: null, max_conf: null };
  if (!hasOnlyKeys(kv, keys)) {
    return { ok: false, filters: null };
  }
  if (hasOwn(kv, "habitat")) {
    const habitat = pickEnum(kv.habitat, HABITATS);
    if (habitat === null) {
      return { ok: false, filters: null };
    }
    filters.habitat = habitat;
  }
  if (hasOwn(kv, "kind")) {
    const kind = pickEnum(kv.kind, KINDS);
    if (kind === null) {
      return { ok: false, filters: null };
    }
    filters.kind = kind;
  }
  if (hasOwn(kv, "min_conf")) {
    const low = toInt(kv.min_conf, CONF_LOW, CONF_HIGH);
    if (!low.ok) {
      return { ok: false, filters: null };
    }
    filters.min_conf = low.value;
  }
  if (hasOwn(kv, "max_conf")) {
    const high = toInt(kv.max_conf, CONF_LOW, CONF_HIGH);
    if (!high.ok) {
      return { ok: false, filters: null };
    }
    filters.max_conf = high.value;
  }
  if (filters.min_conf !== null && filters.max_conf !== null &&
      filters.min_conf > filters.max_conf) {
    return { ok: false, filters: null };
  }
  return { ok: true, filters: filters };
}

function selectObservations(registry, filters) {
  const chosen = [];
  for (const observation of registry.allObservations()) {
    const species = registry.getSpecies(observation.sid);
    if (species === undefined) {
      continue;
    }
    if (filters.habitat !== null && species.habitat !== filters.habitat) {
      continue;
    }
    if (filters.kind !== null && species.kind !== filters.kind) {
      continue;
    }
    if (filters.min_conf !== null && observation.conf < filters.min_conf) {
      continue;
    }
    if (filters.max_conf !== null && observation.conf > filters.max_conf) {
      continue;
    }
    chosen.push(observation);
  }
  return chosen;
}

function rankSpecies(registry, limit, filters) {
  const rows = [];
  for (const sid of registry.speciesIds()) {
    const species = registry.getSpecies(sid);
    if (filters.habitat !== null && species.habitat !== filters.habitat) {
      continue;
    }
    if (filters.kind !== null && species.kind !== filters.kind) {
      continue;
    }
    const bucket = registry.observationsFor(sid);
    if (bucket.length === 0) {
      continue;
    }
    let points = 0;
    for (const observation of bucket) {
      points += observation.points;
    }
    rows.push({
      sid: sid,
      name: species.name,
      rarity: species.rarity,
      points: points,
      observations: bucket.length,
    });
  }
  rows.sort((left, right) => {
    if (left.points !== right.points) {
      return right.points - left.points;
    }
    if (left.rarity !== right.rarity) {
      return right.rarity - left.rarity;
    }
    if (left.sid < right.sid) {
      return -1;
    }
    if (left.sid > right.sid) {
      return 1;
    }
    return 0;
  });
  return rows.slice(0, limit);
}

module.exports = {
  REPORT_KEYS: REPORT_KEYS,
  RANK_KEYS: RANK_KEYS,
  parseFilters: parseFilters,
  selectObservations: selectObservations,
  rankSpecies: rankSpecies,
};
