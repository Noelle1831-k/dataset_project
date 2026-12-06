"use strict";

const { CommandError } = require("./parser");

function effectiveMs(clip) {
  const numerator = clip.durationMs * 10000;
  return Math.floor((numerator + clip.speedBp - 1) / clip.speedBp);
}

function comesBefore(left, right) {
  const leftEff = effectiveMs({ durationMs: left.durationMs, speedBp: left.speedBp });
  const rightEff = effectiveMs({ durationMs: right.durationMs, speedBp: right.speedBp });
  if (leftEff !== rightEff) {
    return leftEff > rightEff;
  }
  if (left.cell !== right.cell) {
    return left.cell < right.cell;
  }
  return left.id < right.id;
}

function insertionOrder(clips) {
  const ordered = clips.slice();
  let index = 1;
  while (index < ordered.length) {
    const current = ordered[index];
    let cursor = index - 1;
    while (cursor >= 0 && comesBefore(current, ordered[cursor])) {
      ordered[cursor + 1] = ordered[cursor];
      cursor -= 1;
    }
    ordered[cursor + 1] = current;
    index += 1;
  }
  return ordered;
}

function rankReport(store, pid, limit) {
  const project = store.project(pid);
  if (project === undefined) {
    throw new CommandError("NOT_FOUND");
  }
  const ordered = insertionOrder(store.projectClips(pid));
  const count = Math.min(limit, ordered.length);
  const lines = [`RANK ${pid} ${count}`];
  for (let offset = 0; offset < count; offset += 1) {
    const clip = ordered[offset];
    lines.push(`${offset + 1} ${clip.id} ${effectiveMs(clip)} ${clip.cell}`);
  }
  lines.push(`END ${count}`);
  return lines.join("\n");
}

module.exports = { effectiveMs, comesBefore, insertionOrder, rankReport };
