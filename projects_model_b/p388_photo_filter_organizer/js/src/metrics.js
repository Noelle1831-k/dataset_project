"use strict";

const LOW_RATING = 60;

function sortedValues(records) {
  // Collect ratings into an ascending integer array.
  const values = records.map((record) => record.rating);
  values.sort((left, right) => left - right);
  return values;
}

function meanInt(values) {
  // Floor mean over a non-negative integer list, zero for an empty list.
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianInt(values) {
  // Floor median; even counts average the two middle samples.
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentileInt(values, numerator, denominator) {
  // Sample the index floor(numerator*(n-1)/denominator) of a sorted copy.
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let index = Math.floor((numerator * (ordered.length - 1)) / denominator);
  if (index < 0) {
    index = 0;
  }
  if (index >= ordered.length) {
    index = ordered.length - 1;
  }
  return ordered[index];
}

function outliers(records, threshold) {
  // Return records strictly below the rating threshold ordered by id.
  const limit = threshold === undefined ? LOW_RATING : threshold;
  const cold = records.filter((record) => record.rating < limit);
  cold.sort((left, right) => (left.fid < right.fid ? -1 : left.fid > right.fid ? 1 : 0));
  return cold;
}

function topByUses(records) {
  // Pick the most used record, resolving ties by ascending identifier.
  if (records.length === 0) {
    return null;
  }
  let best = records[0];
  for (const record of records) {
    if (record.uses > best.uses) {
      best = record;
    } else if (record.uses === best.uses && record.fid < best.fid) {
      best = record;
    }
  }
  return best;
}

function renderReport(registry) {
  // Build the deterministic REPORT block for the current repository state.
  const records = registry.values();
  const lines = [`OK REPORT ${records.length}`];
  const categories = registry.categoryCounts();
  lines.push(`CATEGORIES ${categories.length}`);
  for (const [name, count] of categories) {
    lines.push(`${name} ${count}`);
  }
  const styles = registry.styleCounts();
  lines.push(`STYLES ${styles.length}`);
  for (const [name, count] of styles) {
    lines.push(`${name} ${count}`);
  }
  const values = sortedValues(records);
  lines.push(
    `RATING mean=${meanInt(values)} median=${medianInt(values)} ` +
      `p90=${percentileInt(values, 9, 10)} min=${values.length === 0 ? 0 : values[0]} ` +
      `max=${values.length === 0 ? 0 : values[values.length - 1]}`
  );
  let totalUses = 0;
  for (const record of records) {
    totalUses += record.uses;
  }
  const top = topByUses(records);
  lines.push(
    `USES total=${totalUses} mean=${meanInt(records.map((record) => record.uses))} ` +
      `top=${top === null ? "-" : top.fid}`
  );
  const cold = outliers(records, LOW_RATING);
  lines.push(`OUTLIERS ${cold.length}`);
  for (const record of cold) {
    lines.push(`${record.fid} ${record.rating}`);
  }
  return { ok: true, lines, stop: false };
}

function renderInspect(record) {
  // Build the INSPECT detail block for one record.
  const lines = [`OK INSPECT ${record.fid}`];
  lines.push(`NAME ${record.name.length === 0 ? "-" : record.name}`);
  lines.push(`CATEGORY ${record.categoryText()}`);
  lines.push(`STYLE ${record.style}`);
  lines.push(`RATING ${record.rating}`);
  lines.push(`USES ${record.uses}`);
  lines.push(`TAGS ${record.tags.length} ${record.tagText()}`);
  return { ok: true, lines, stop: false };
}

module.exports = {
  LOW_RATING,
  sortedValues,
  meanInt,
  medianInt,
  percentileInt,
  outliers,
  topByUses,
  renderReport,
  renderInspect
};
