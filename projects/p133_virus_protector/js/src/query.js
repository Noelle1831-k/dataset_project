"use strict";

const { topK } = require("./ranking");

function selectStatus(records, status) {
  if (status === "ALL") {
    return records.slice();
  }
  const selected = [];
  for (let i = 0; i < records.length; i += 1) {
    if (records[i].status === status) {
      selected.push(records[i]);
    }
  }
  return selected;
}

function audit(store, status, limit) {
  const selected = selectStatus(store.values(), status);
  const visible = topK(selected, limit);
  const lines = ["AUDIT " + String(selected.length)];
  let rank = 0;
  while (rank < visible.length) {
    const threat = visible[rank];
    rank += 1;
    const row = [
      "THREAT",
      String(rank),
      threat.ident,
      threat.name,
      String(threat.severity),
      String(threat.size),
      threat.status,
    ];
    lines.push(row.join(" "));
  }
  return lines;
}

module.exports = { selectStatus, audit };
