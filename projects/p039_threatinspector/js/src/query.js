"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function cmdScan(tokens, st) {
  if (!parser.validateArity(tokens, 2)) {
    return parser.errorLine("ARG_COUNT");
  }
  const fid = parser.parseId(tokens[1]);
  if (fid === null) {
    return parser.errorLine("BAD_ID");
  }
  const rec = st.get(fid);
  if (rec === null) {
    return parser.errorLine("NOT_FOUND");
  }
  const threat = ranking.threatOf(rec);
  return ["SCAN " + fid + " " + String(threat) + " " +
    ranking.verdictOf(threat) + " " + ranking.actionOf(threat)];
}

function selectedRecords(st, clsToken, minScore) {
  const result = [];
  const ids = st.sortedIds();
  for (let i = 0; i < ids.length; i += 1) {
    const rec = st.get(ids[i]);
    if (rec === null) {
      continue;
    }
    if (clsToken !== "ALL" && rec.cls !== clsToken) {
      continue;
    }
    if (rec.score < minScore) {
      continue;
    }
    result.push(rec);
  }
  return result;
}

function cmdList(tokens, st) {
  if (!parser.validateArity(tokens, 3)) {
    return parser.errorLine("ARG_COUNT");
  }
  const clsToken = tokens[1];
  if (clsToken !== "ALL" && parser.parseClass(clsToken) === null) {
    return parser.errorLine("BAD_CLASS");
  }
  const minScore = parser.parseIntStrict(tokens[2], 0, 100);
  if (minScore === null) {
    return parser.errorLine("BAD_INT");
  }
  const rows = selectedRecords(st, clsToken, minScore);
  if (rows.length === 0) {
    return ["EMPTY"];
  }
  const lines = [];
  for (let i = 0; i < rows.length; i += 1) {
    const rec = rows[i];
    lines.push("ITEM " + rec.fid + " " + rec.name + " " + String(rec.score) +
      " " + rec.cls + " " + String(rec.flags) + " " +
      String(ranking.threatOf(rec)));
  }
  return lines;
}

module.exports = { cmdScan, selectedRecords, cmdList };
