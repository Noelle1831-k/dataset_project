"use strict";

const { coverageBp } = require("./domain");

function formatSource(source) {
  return `SRC id=${source.id} title=${source.title} category=${source.category} ` +
    `pages=${source.pages} quality=${source.quality} highlights=${source.spans.length} ` +
    `coverage_bp=${coverageBp(source.spans, source.pages)}`;
}

function medianPages(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function p90Pages(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const rank = Math.floor((9 * ordered.length + 9) / 10);
  return ordered[Math.max(0, rank - 1)];
}

function buildReport(records, version) {
  const lines = [`OK report version=${version}`];
  const count = records.length;
  const pages = records.map((source) => source.pages);
  let totalPages = 0;
  let totalQuality = 0;
  let totalCoverage = 0;
  const categories = new Map();
  for (const source of records) {
    totalPages += source.pages;
    totalQuality += source.quality;
    totalCoverage += coverageBp(source.spans, source.pages);
    const key = source.category.toLowerCase();
    categories.set(key, (categories.get(key) || 0) + 1);
  }
  let topCategory = "-";
  if (categories.size > 0) {
    const ranked = Array.from(categories.entries()).sort((a, b) => b[1] - a[1] || (a[0] < b[0] ? -1 : 1));
    topCategory = ranked[0][0];
  }
  let largest = "-";
  if (records.length > 0) {
    const ranked = records.slice().sort((a, b) => b.pages - a.pages ||
      (a.id.toLowerCase() < b.id.toLowerCase() ? -1 : 1));
    largest = ranked[0].id;
  }
  lines.push(`records=${count}`);
  lines.push(`pages_total=${totalPages}`);
  lines.push(`pages_mean_bp=${count > 0 ? Math.floor((totalPages * 1000) / count) : 0}`);
  lines.push(`pages_median=${medianPages(pages)}`);
  lines.push(`pages_p90=${p90Pages(pages)}`);
  lines.push(`quality_mean_bp=${count > 0 ? Math.floor((totalQuality * 1000) / count) : 0}`);
  lines.push(`coverage_mean_bp=${count > 0 ? Math.floor(totalCoverage / count) : 0}`);
  lines.push(`top_category=${topCategory}`);
  lines.push(`largest=${largest}`);
  return lines;
}

module.exports = { formatSource, medianPages, p90Pages, buildReport };
