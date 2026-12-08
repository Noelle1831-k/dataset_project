"use strict";

function compareId(left, right) {
  if (left.fid < right.fid) return -1;
  if (left.fid > right.fid) return 1;
  return 0;
}

function select(facilities, kind = "all", sortKey = "appeal", limit = 3) {
  const filtered = kind === "all" ? facilities : facilities.filter((item) => item.kind === kind);
  let ordered;
  if (sortKey === "id") {
    ordered = filtered.slice().sort(compareId);
  } else {
    ordered = filtered.slice().sort((left, right) => {
      const delta = right[sortKey] - left[sortKey];
      return delta !== 0 ? delta : compareId(left, right);
    });
  }
  return limit < 0 ? [] : ordered.slice(0, limit);
}

function renderTop(rows) {
  const lines = [`TOP n=${rows.length}`];
  rows.forEach((item, index) => {
    lines.push(`FACILITY rank=${index + 1} id=${item.fid} kind=${item.kind} appeal=${item.appeal} capacity=${item.capacity} cost=${item.cost}`);
  });
  return lines;
}

function validKind(kind) {
  return kind === "all" || ["hotel", "restaurant", "sport", "spa"].includes(kind);
}

function validSort(sortKey) {
  return ["appeal", "capacity", "cost", "id"].includes(sortKey);
}

module.exports = { select, renderTop, validKind, validSort };
