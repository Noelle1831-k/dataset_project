"use strict";

const { metricIsValid } = require("./domain");
const { CommandError, decodeInt, decodeLabel, rejectUnknown } = require("./lexer");
const { metricValue, summarize } = require("./metrics");

function has(params, key) {
  return Object.prototype.hasOwnProperty.call(params, key);
}

function filterDatasets(registry, params) {
  rejectUnknown(params, ["group", "min_count", "max_missing_bp", "min_mean_x100"]);
  const group = has(params, "group") ? decodeLabel(params.group) : null;
  const minCount = has(params, "min_count") ? decodeInt(params.min_count, "min_count", 0, 20000) : 0;
  const maxMissing = has(params, "max_missing_bp")
    ? decodeInt(params.max_missing_bp, "max_missing_bp", 0, 10000)
    : 10000;
  const minMean = has(params, "min_mean_x100")
    ? decodeInt(params.min_mean_x100, "min_mean_x100", -100000000000, 100000000000)
    : -100000000000;
  const lines = [];
  let matched = 0;
  for (const dataset of registry.allSorted()) {
    const stats = summarize(dataset);
    if (group !== null && dataset.group !== group) continue;
    if (stats.count < minCount || stats.missing_bp > maxMissing) continue;
    if (stats.mean_x100 < minMean) continue;
    lines.push(
      `FILTER id=${dataset.ident} name=${dataset.name} group=${dataset.group} ` +
      `count=${stats.count} missing_bp=${stats.missing_bp} mean_x100=${stats.mean_x100}`
    );
    matched += 1;
  }
  lines.push(`OK FILTER matched=${matched}`);
  return lines;
}

function rankDatasets(registry, params) {
  rejectUnknown(params, ["metric", "top"]);
  if (!has(params, "metric")) throw new CommandError("BAD_ARG");
  const metric = params.metric.toLowerCase();
  if (!metricIsValid(metric)) throw new CommandError("BAD_ARG");
  const top = has(params, "top") ? decodeInt(params.top, "top", 1, 100) : 3;
  const ranked = [];
  for (const dataset of registry.allSorted()) {
    ranked.push({ id: dataset.ident, value: metricValue(summarize(dataset), metric) });
  }
  ranked.sort((left, right) => {
    if (left.value !== right.value) return right.value - left.value;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  });
  const chosen = ranked.slice(0, top);
  const lines = chosen.map(
    (entry, index) => `RANK pos=${index + 1} id=${entry.id} metric=${metric} value=${entry.value}`
  );
  lines.push(`OK RANK ranked=${chosen.length}`);
  return lines;
}

module.exports = { filterDatasets, rankDatasets };
