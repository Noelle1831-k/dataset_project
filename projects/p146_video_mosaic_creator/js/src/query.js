"use strict";

const { CommandError } = require("./parser");
const ranking = require("./ranking");

function fieldKey(field) {
  if (field === "duration") {
    return "durationMs";
  }
  if (field === "speed") {
    return "speedBp";
  }
  return "cell";
}

function compareCell(left, right) {
  if (left.cell !== right.cell) {
    return left.cell - right.cell;
  }
  if (left.id < right.id) {
    return -1;
  }
  return left.id > right.id ? 1 : 0;
}

function filteredClips(store, project, field, low, high) {
  const result = [];
  const key = field === null ? null : fieldKey(field);
  for (const clip of store.projectClips(project.id)) {
    if (key !== null) {
      const value = clip[key];
      if (value < low || value > high) {
        continue;
      }
    }
    result.push(clip);
  }
  result.sort(compareCell);
  return result;
}

function queryReport(store, pid, field = null, low = 0, high = 0) {
  const project = store.project(pid);
  if (project === undefined) {
    throw new CommandError("NOT_FOUND");
  }
  const allClips = store.projectClips(pid);
  const coverage = Math.floor((allClips.length * 10000) / store.cellCount(project));
  const lines = [
    `PROJECT ${pid} ${project.rows} ${project.cols} ${allClips.length} ${allClips.length} ${coverage}`,
  ];
  const chosen = filteredClips(store, project, field, low, high);
  for (const clip of chosen) {
    lines.push(
      `CLIP ${clip.id} ${clip.cell} ${clip.durationMs} ${clip.speedBp} ${ranking.effectiveMs(clip)}`
    );
  }
  lines.push(`END ${chosen.length}`);
  return lines.join("\n");
}

module.exports = { fieldKey, filteredClips, queryReport };
