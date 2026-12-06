"use strict";

const { parseInteger, validCountry, validKind } = require("./parser");

function siteValue(site) {
  return Math.floor((site.rating * 1000) / (site.duration + 50));
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function rankCompare(left, right) {
  const leftValue = siteValue(left);
  const rightValue = siteValue(right);
  if (leftValue !== rightValue) {
    return rightValue - leftValue;
  }
  if (left.fee !== right.fee) {
    return left.fee - right.fee;
  }
  return compareIds(left.id, right.id);
}

function cmdTop(state, parts) {
  if (parts.length < 2 || parts.length > 4) {
    return "ERR SYNTAX";
  }
  const limit = parseInteger(parts[1], 1, 100);
  if (limit === null) {
    return "ERR RANGE";
  }
  let country = null;
  let kind = null;
  if (parts.length >= 3) {
    country = parts[2];
    if (!validCountry(country)) {
      return "ERR ARG";
    }
  }
  if (parts.length === 4) {
    kind = parts[3];
    if (!validKind(kind)) {
      return "ERR KIND";
    }
  }
  const candidates = [];
  for (const site of state.siteList()) {
    if (country !== null && site.country !== country) {
      continue;
    }
    if (kind !== null && site.kind !== kind) {
      continue;
    }
    candidates.push(site);
  }
  candidates.sort(rankCompare);
  const chosen = candidates.slice(0, limit);
  const lines = ["TOP " + chosen.length];
  let position = 0;
  for (const site of chosen) {
    position += 1;
    lines.push("R " + position + " " + site.id + " " + siteValue(site) + " " + site.rating);
  }
  return lines.join("\n");
}

module.exports = { siteValue, rankCompare, cmdTop };
