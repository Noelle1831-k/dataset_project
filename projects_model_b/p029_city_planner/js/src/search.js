"use strict";

// Predicate filtering, stable multi-key ordering, and top-K district ranks.
const domain = require("./domain");
const { LexError, parseIdent, parseIntField, parseChoice } = require("./lexer");
const metrics = require("./metrics");

const VALID_MODES = ["summary", "list", "rank"];
const LIST_SORTS = ["id", "level", "tax", "capacity", "jobs", "district"];
const RANK_SORTS = ["score", "capacity", "jobs", "tax"];

function optionalKind(fields) {
  if (!Object.prototype.hasOwnProperty.call(fields, "kind")) return null;
  const kind = fields.kind.toLowerCase();
  if (!Object.prototype.hasOwnProperty.call(domain.KIND_PROFILES, kind)) {
    throw new LexError("KIND");
  }
  return kind;
}

function rowValue(building, key) {
  if (key === "level") return building.level;
  if (key === "tax") return domain.buildingTax(building);
  if (key === "capacity") return domain.buildingCapacity(building);
  return domain.buildingJobs(building);
}

function sortRows(rows, key, order) {
  const direction = order === "desc" ? -1 : 1;
  return rows.slice().sort((left, right) => {
    let primary = 0;
    if (key === "id") primary = domain.compareText(left.ident, right.ident);
    else if (key === "district") primary = domain.compareText(left.district, right.district);
    else primary = rowValue(left, key) - rowValue(right, key);
    if (primary !== 0) return primary * direction;
    if (key === "id") return 0;
    return domain.compareText(left.ident, right.ident);
  });
}

function queryList(registry, fields) {
  const kind = optionalKind(fields);
  let district = parseIdent(fields, "district", false);
  if (district !== null) district = district.toLowerCase();
  const sort = parseChoice(fields, "sort", LIST_SORTS, "id", "SORT");
  const order = parseChoice(fields, "order", ["asc", "desc"], "asc", "MODE");
  const limit = parseIntField(fields, "limit", 20, 1, 50);
  const rows = registry.ordered().filter((building) => (
    (kind === null || building.kind === kind) &&
    (district === null || building.district === district)
  ));
  const selected = sortRows(rows, sort, order).slice(0, limit);
  const lines = selected.map((building) => metrics.renderRow(building));
  lines.push(`COUNT matched=${rows.length} shown=${selected.length}`);
  return lines;
}

function collectDistricts(registry) {
  const groups = {};
  for (const building of registry.ordered()) {
    if (!Object.prototype.hasOwnProperty.call(groups, building.district)) {
      groups[building.district] = {
        district: building.district, buildings: 0, capacity: 0,
        jobs: 0, tax: 0, upkeep: 0, score: 0,
      };
    }
    const row = groups[building.district];
    row.buildings += 1;
    row.capacity += domain.buildingCapacity(building);
    row.jobs += domain.buildingJobs(building);
    row.tax += domain.buildingTax(building);
    row.upkeep += domain.KIND_PROFILES[building.kind].upkeep * building.level;
    row.score = metrics.districtScore(row);
  }
  return Object.values(groups);
}

function queryRank(registry, fields) {
  const sort = parseChoice(fields, "sort", RANK_SORTS, "score", "SORT");
  const order = parseChoice(fields, "order", ["asc", "desc"], "desc", "MODE");
  const limit = parseIntField(fields, "limit", 10, 1, 50);
  const direction = order === "desc" ? -1 : 1;
  const rows = collectDistricts(registry).sort((left, right) => {
    const primary = left[sort] - right[sort];
    if (primary !== 0) return primary * direction;
    return domain.compareText(left.district, right.district);
  });
  const selected = rows.slice(0, limit);
  const lines = selected.map((row, index) => metrics.renderRank(index + 1, row));
  lines.push(`COUNT districts=${rows.length} shown=${selected.length}`);
  return lines;
}

function runQuery(registry, fields) {
  if (!registry.isActive()) throw new LexError("STATE");
  const mode = parseChoice(fields, "mode", VALID_MODES, "summary", "MODE");
  if (mode === "summary") {
    for (const key of ["kind", "district", "sort", "order", "limit"]) {
      if (Object.prototype.hasOwnProperty.call(fields, key)) {
        throw new LexError("SYNTAX");
      }
    }
    return metrics.renderSummary(registry);
  }
  return mode === "list" ? queryList(registry, fields) : queryRank(registry, fields);
}

module.exports = { runQuery, queryList, queryRank, collectDistricts, sortRows };
