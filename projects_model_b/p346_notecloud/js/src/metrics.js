"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

const REPORT_KEYS = ["nb"];

function summarize(rows) {
  let total = 0;
  let pinned = 0;
  const words = [];
  for (const note of rows) {
    total += note.words;
    words.push(note.words);
    if (note.pinned === 1) {
      pinned += 1;
    }
  }
  words.sort((left, right) => left - right);
  const count = rows.length;
  const mean = count === 0 ? 0 : Math.floor(total / count);
  return {
    count,
    total,
    mean,
    median: domain.lowerMedian(words),
    pinned,
  };
}

function tagProfile(rows) {
  const counts = {};
  for (const note of rows) {
    for (const tag of note.tags) {
      counts[tag] = (counts[tag] || 0) + 1;
    }
  }
  const names = Object.keys(counts).sort();
  if (!names.length) {
    return { topTag: "-", distinct: 0 };
  }
  let best = names[0];
  for (const name of names) {
    if (counts[name] > counts[best]) {
      best = name;
    }
  }
  return { topTag: best, distinct: names.length };
}

function buildReport(reg, params) {
  lexer.rejectUnknown(params, REPORT_KEYS);
  let nbId = null;
  if (params.nb !== undefined) {
    nbId = lexer.decodeInt(params.nb);
    if (reg.notebook(nbId) === undefined) {
      throw new lexer.ProtocolError("NO_NB");
    }
  }
  const rows = nbId === null ? reg.liveNotes() : reg.notesIn(nbId);
  const stats = summarize(rows);
  const profile = tagProfile(rows);
  const label = nbId === null ? "ALL" : String(nbId);
  const line = `OK REPORT nb=${label} notes=${stats.count} words=${stats.total} ` +
    `mean=${stats.mean} median=${stats.median} pinned=${stats.pinned} ` +
    `top_tag=${profile.topTag} ntags=${profile.distinct} rev=${reg.revisionValue()}`;
  return [line];
}

module.exports = { buildReport, summarize, tagProfile, REPORT_KEYS };
