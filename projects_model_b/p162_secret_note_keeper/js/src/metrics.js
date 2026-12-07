"use strict";

const domain = require("./domain");

function summary(notes) {
  const values = notes.map((note) => note.priority).sort((a, b) => a - b);
  const count = values.length;
  let total = 0;
  for (const value of values) {
    total += value;
  }
  let median = 0;
  if (count % 2 === 1) {
    median = values[Math.floor(count / 2)];
  } else {
    const middle = count / 2;
    median = Math.floor((values[middle - 1] + values[middle]) / 2);
  }
  const low = values[0];
  const high = values[count - 1];
  return {
    count,
    mean: Math.floor(total / count),
    median,
    low,
    high,
    spread: high - low,
  };
}

function renderStats(notes) {
  if (!notes.length) {
    return "STATS count=0 avg=0 median=0 min=0 max=0 spread=0";
  }
  const stats = summary(notes);
  return `STATS count=${stats.count} avg=${stats.mean} median=${stats.median} ` +
    `min=${stats.low} max=${stats.high} spread=${stats.spread}`;
}

function renderNote(note) {
  const text = domain.cipherBody(note.body);
  const checksum = domain.cipherChecksum(note.body);
  return `NOTE id=${note.id} notebook=${note.notebook} title=${note.title} ` +
    `priority=${note.priority} rev=${note.rev} body=${text} checksum=${checksum}`;
}

function renderListNote(note) {
  return `NOTE id=${note.id} notebook=${note.notebook} title=${note.title} ` +
    `priority=${note.priority} rev=${note.rev}`;
}

function renderRank(rank, note) {
  return `RANK rank=${rank} id=${note.id} priority=${note.priority} title=${note.title}`;
}

function buildReport(notes, shown) {
  const lines = [renderStats(notes)];
  if (!notes.length) {
    lines.push("NONE count=0");
    return lines;
  }
  for (let index = 0; index < shown.length; index += 1) {
    lines.push(renderRank(index + 1, shown[index]));
  }
  return lines;
}

module.exports = { summary, renderStats, renderNote, renderListNote, renderRank, buildReport };
