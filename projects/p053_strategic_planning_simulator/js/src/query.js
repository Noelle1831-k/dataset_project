"use strict";

const KINDS = ["INF", "ARM", "AIR", "SEA"];

function sortById(units) {
  const rows = units.slice();
  rows.sort((a, b) => {
    if (a.uid < b.uid) {
      return -1;
    }
    if (a.uid > b.uid) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function filterKind(units, kind) {
  return units.filter((unit) => unit.kind === kind);
}

function filterLive(units) {
  return units.filter((unit) => unit.status !== "RETIRED");
}

function filterActive(units) {
  return units.filter((unit) => unit.status === "ACTIVE");
}

function filterPowerAtLeast(units, floor) {
  return units.filter((unit) => unit.power >= floor);
}

function formatUnit(unit) {
  return "UNIT " + unit.uid + " " + unit.name + " " + unit.kind + " " +
    unit.power + " " + unit.cost + " " + unit.status;
}

function opList(store, args) {
  if (args.length > 1) {
    return ["ERR ARG"];
  }
  let kind = null;
  if (args.length === 1) {
    kind = args[0];
    if (KINDS.indexOf(kind) < 0) {
      return ["ERR ARG"];
    }
  }
  let rows = [];
  for (const uid of store.ids()) {
    rows.push(store.units.get(uid));
  }
  rows = filterLive(rows);
  if (kind !== null) {
    rows = filterKind(rows, kind);
  }
  rows = sortById(rows);
  if (rows.length === 0) {
    return ["EMPTY"];
  }
  return rows.map((unit) => formatUnit(unit));
}

function opQuery(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const unit = store.get(args[0]);
  if (unit === null) {
    return ["ERR NOENT"];
  }
  return [formatUnit(unit)];
}

module.exports = {
  sortById,
  filterKind,
  filterLive,
  filterActive,
  filterPowerAtLeast,
  formatUnit,
  opList,
  opQuery,
};
