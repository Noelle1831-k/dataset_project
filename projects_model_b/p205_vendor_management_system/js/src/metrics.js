"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const ops = require("./ops");

const GROUP_KEYS = ["status", "tier", "category", "none"];

function meanOf(values) {
  let total = 0;
  for (let index = 0; index < values.length; index += 1) total += values[index];
  if (values.length === 0) return 0;
  return Math.floor(total / values.length);
}

function medianOf(values) {
  if (values.length === 0) return 0;
  const data = values.slice(0).sort(function (left, right) { return left - right; });
  const mid = Math.floor(data.length / 2);
  if (data.length % 2 === 1) return data[mid];
  return Math.floor((data[mid - 1] + data[mid]) / 2);
}

function percentileOf(values, pct) {
  if (values.length === 0) return 0;
  const data = values.slice(0).sort(function (left, right) { return left - right; });
  const index = Math.floor(((data.length - 1) * pct) / 100);
  return data[index];
}

function meanOfValues(total, count) {
  if (count === 0) return 0;
  return Math.floor(total / count);
}

function groupKey(vendor, group) {
  if (group === "status") return vendor.status;
  if (group === "tier") return "T" + vendor.tier;
  return vendor.category;
}

function buildGroups(reg, group) {
  const buckets = {};
  const vendors = reg.ordered();
  for (let index = 0; index < vendors.length; index += 1) {
    const key = groupKey(vendors[index], group);
    if (buckets[key] === undefined) buckets[key] = { n: 0, spend: 0, perf: 0 };
    buckets[key].n += 1;
    buckets[key].spend += vendors[index].spend;
    buckets[key].perf += vendors[index].perf();
  }
  const keys = Object.keys(buckets);
  keys.sort();
  const out = [];
  for (let index = 0; index < keys.length; index += 1) {
    const bucket = buckets[keys[index]];
    out.push([keys[index], bucket.n, bucket.spend, meanOfValues(bucket.perf, bucket.n)]);
  }
  return out;
}

function handleReport(reg, jrn, tok) {
  if (tok.pos.length !== 0) return ops.fail("SYNTAX", "report takes options only");
  const bad = ops.unknownFields(tok.kv, ["group", "top"]);
  if (bad !== null) return ops.fail("ARG", "unknown option " + bad);
  const group = tok.kv.group === undefined ? "none" : tok.kv.group;
  if (GROUP_KEYS.indexOf(group) < 0) return ops.fail("ARG", "unknown group " + group);
  let top = 0;
  if (tok.kv.top !== undefined) {
    const decoded = lexer.decodeInt(tok.kv.top, 1, 100);
    if (!decoded.ok) return ops.fail("RANGE", "top out of range");
    top = decoded.value;
  }
  if (reg.count() === 0) return ops.fail("EMPTY", "no vendors registered");
  const vendors = reg.ordered();
  const perfValues = [];
  const riskValues = [];
  for (let index = 0; index < vendors.length; index += 1) {
    perfValues.push(vendors[index].perf());
    riskValues.push(vendors[index].risk());
  }
  const stat = jrn.summary();
  const head = "OK REPORT vendors=" + reg.count() + " spend_total=" + reg.spendTotal()
    + " perf_mean=" + meanOf(perfValues) + " perf_median=" + medianOf(perfValues)
    + " perf_p90=" + percentileOf(perfValues, 90) + " risk_mean=" + meanOf(riskValues)
    + " active=" + reg.statusCount(domain.STATUS_ACTIVE)
    + " probation=" + reg.statusCount(domain.STATUS_PROBATION)
    + " suspended=" + reg.statusCount(domain.STATUS_SUSPENDED);
  const lines = [head];
  lines.push("JOURNAL pushed=" + stat.pushed + " depth=" + stat.depth + " rollbacks="
    + stat.rollbacks + " last=" + stat.last);
  if (group !== "none") {
    let rows = buildGroups(reg, group);
    rows.sort(function (left, right) {
      if (left[1] !== right[1]) return right[1] - left[1];
      if (left[0] < right[0]) return -1;
      if (left[0] > right[0]) return 1;
      return 0;
    });
    if (top > 0) rows = rows.slice(0, top);
    for (let index = 0; index < rows.length; index += 1) {
      const row = rows[index];
      lines.push("G key=" + row[0] + " n=" + row[1] + " spend=" + row[2]
        + " perf_mean=" + row[3]);
    }
  }
  return lines;
}

module.exports = { meanOf, medianOf, percentileOf, buildGroups, handleReport };
