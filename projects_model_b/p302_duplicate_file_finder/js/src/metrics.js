"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const search = require("./search");

function computeStats(records, groups) {
  const count = records.length;
  const sizes = records.map((record) => record.size).sort((a, b) => a - b);
  let total = 0;
  for (const value of sizes) total += value;
  const mean = count ? Math.floor(total / count) : 0;
  let median = 0;
  let p90 = 0;
  if (count === 1) {
    median = sizes[0];
    p90 = sizes[0];
  } else if (count > 1 && count % 2 === 1) {
    median = sizes[Math.floor(count / 2)];
    p90 = sizes[Math.floor(((count - 1) * 90) / 100)];
  } else if (count > 1) {
    median = Math.floor((sizes[count / 2 - 1] + sizes[count / 2]) / 2);
    p90 = sizes[Math.floor(((count - 1) * 90) / 100)];
  }
  let outliers = 0;
  for (const value of sizes) if (value > mean * 2) outliers += 1;
  const { duplicates, reclaim } = search.totals(groups);
  const rate = count ? Math.floor((duplicates * 10000) / count) : 0;
  return { files: count, groups: groups.length, duplicates, reclaim, mean, median, p90, outliers, rate };
}

function renderGroups(records, top) {
  const groups = search.buildGroups(records);
  const { duplicates, reclaim } = search.totals(groups);
  const lines = [`REPORT groups=${groups.length} duplicates=${duplicates} reclaim=${reclaim}`];
  for (const group of search.topGroups(groups, top)) {
    lines.push(`GROUP size=${group.size} hash=${group.hash} count=${group.count} reclaim=${group.reclaim} keep=${group.keep}`);
    for (const record of group.files) lines.push(domain.fileLine(record));
  }
  return lines;
}

function renderStats(records) {
  const groups = search.buildGroups(records);
  const values = computeStats(records, groups);
  return [`STATS files=${values.files} groups=${values.groups} duplicates=${values.duplicates} reclaim=${values.reclaim} mean_size=${values.mean} median_size=${values.median} p90_size=${values.p90} outliers=${values.outliers} dup_rate_bp=${values.rate}`];
}

function prepareReport(fields) {
  lexer.requireOnly(fields, ["mode", "top"]);
  const mode = fields.mode === undefined ? "groups" : fields.mode;
  if (mode !== "groups" && mode !== "stats") throw new lexer.ProtocolError("ERR ARG");
  const top = fields.top === undefined ? 5 : lexer.parseUint(fields.top, 1, domain.MAX_TOP);
  return { mode, top };
}

function renderFilter(matches, limit) {
  const shown = matches.slice(0, limit);
  const lines = [`FILTER matched=${matches.length} shown=${shown.length}`];
  for (const record of shown) lines.push(domain.fileLine(record, true));
  return lines;
}

module.exports = { computeStats, renderGroups, renderStats, prepareReport, renderFilter };
