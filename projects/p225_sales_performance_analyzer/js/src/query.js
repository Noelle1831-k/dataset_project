"use strict";

const { expectArgc, expectRange, fail, parseInteger, parseId, parseRegion, AMOUNT_MAX } = require("./parser");

function formatRecord(rec) {
  const parts = ["REC", String(rec.id), rec.rep, rec.region, String(rec.amount), String(rec.units)];
  return parts.join(" ");
}

function getOne(store, tokens) {
  expectArgc(tokens, 2);
  const rid = parseId(tokens[1]);
  const rec = store.require(rid);
  return [formatRecord(rec)];
}

function matches(rec, region, low, high) {
  if (region !== null && rec.region !== region) {
    return false;
  }
  if (low !== null && rec.amount < low) {
    return false;
  }
  if (high !== null && rec.amount > high) {
    return false;
  }
  return true;
}

function parseFilter(tokens) {
  const n = expectRange(tokens, 1, 4);
  let region = null;
  let low = null;
  let high = null;
  if (n >= 2) {
    region = parseRegion(tokens[1]);
  }
  if (n === 3) {
    fail("SYNTAX");
  }
  if (n === 4) {
    low = parseInteger(tokens[2], 0, AMOUNT_MAX);
    high = parseInteger(tokens[3], 0, AMOUNT_MAX);
    if (low > high) {
      fail("RANGE");
    }
  }
  return { region: region, low: low, high: high };
}

function listRecords(store, tokens) {
  const filter = parseFilter(tokens);
  const ids = store.idsSorted();
  const body = [];
  const scanned = { count: 0 };
  for (const rid of ids) {
    const rec = store.records.get(rid);
    scanned.count += 1;
    if (!matches(rec, filter.region, filter.low, filter.high)) {
      continue;
    }
    body.push(formatRecord(rec));
  }
  const header = "LIST " + String(body.length);
  return [header].concat(body);
}

module.exports = { formatRecord, getOne, matches, parseFilter, listRecords };
