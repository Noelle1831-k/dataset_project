"use strict";

const { tagList } = require("./domain");

function formatSnippet(snippet) {
  const tags = snippet.tags.length > 0 ? snippet.tags : "-";
  return `SNIP id=${snippet.ident} lang=${snippet.lang} quality=${snippet.quality} ` +
    `lines=${snippet.lines} title=${snippet.title} tags=${tags}`;
}

function formatRank(position, snippet) {
  return `RANK pos=${position} id=${snippet.ident} quality=${snippet.quality} ` +
    `lines=${snippet.lines} title=${snippet.title}`;
}

function computeStats(items) {
  const qualities = items.map((item) => item.quality).sort((a, b) => a - b);
  const count = qualities.length;
  if (count === 0) {
    return { total: 0, langs: 0, tags: 0, avg: 0, median: 0, p90: 0, low: 0, high: 0 };
  }
  let total = 0;
  let low = 0;
  let high = 0;
  for (const quality of qualities) {
    total += quality;
    if (quality < 40) low += 1;
    if (quality >= 75) high += 1;
  }
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? qualities[middle]
    : Math.floor((qualities[middle - 1] + qualities[middle]) / 2);
  const rank = Math.floor((90 * count + 99) / 100);
  const p90 = qualities[rank - 1];
  const langs = new Set(items.map((item) => item.lang));
  const tags = new Set();
  for (const item of items) {
    for (const tag of tagList(item)) tags.add(tag);
  }
  return {
    total: count, langs: langs.size, tags: tags.size,
    avg: Math.floor(total / count), median, p90, low, high,
  };
}

function reportSummary(items, lang = null) {
  const stats = computeStats(items);
  const suffix = lang === null ? "" : ` lang=${lang}`;
  return `REPORT total=${stats.total} langs=${stats.langs} tags=${stats.tags} ` +
    `avg_q=${stats.avg} median_q=${stats.median} p90_q=${stats.p90} ` +
    `low=${stats.low} high=${stats.high}${suffix}`;
}

module.exports = { formatSnippet, formatRank, computeStats, reportSummary };
