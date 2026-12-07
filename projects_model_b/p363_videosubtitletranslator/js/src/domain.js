'use strict';

const OPEN = 'open';
const PARTIAL = 'partial';
const COMPLETE = 'complete';
const LOCKED = 'locked';
const STATUSES = [OPEN, PARTIAL, COMPLETE, LOCKED];
const FORMATS = ['srt', 'vtt'];
const LANGS = ['en', 'es', 'fr', 'de', 'ja', 'ko', 'zh', 'pt', 'ru', 'it'];
const MAX_CUES = 400000;
const MAX_CHARS = 8000000;
const LOW_COVERAGE = 5000;

function unitCost(cues, chars) {
  return cues * 7 + Math.floor((chars + 3) / 4);
}

function coverageBps(segs, cues) {
  if (cues <= 0) return 0;
  return Math.floor((segs * 10000) / cues);
}

function classify(segs, cues) {
  if (cues > 0 && segs >= cues) return COMPLETE;
  if (segs <= 0) return OPEN;
  return PARTIAL;
}

function checkFootprint(cues, chars) {
  return !(cues > MAX_CUES || chars > MAX_CHARS);
}

function buildProject(pid, video, src, dst, fmt, cues, chars) {
  return {
    pid,
    video,
    src,
    dst,
    fmt,
    cues,
    chars,
    cost: unitCost(cues, chars),
    rev: 0,
    status: OPEN,
    coverage: 0,
    segs: 0,
  };
}

function snapshot(project) {
  return {
    cues: project.cues,
    chars: project.chars,
    cost: project.cost,
    rev: project.rev,
    status: project.status,
    coverage: project.coverage,
    segs: project.segs,
  };
}

function restore(project, snap) {
  project.cues = snap.cues;
  project.chars = snap.chars;
  project.cost = snap.cost;
  project.rev = snap.rev;
  project.status = snap.status;
  project.coverage = snap.coverage;
  project.segs = snap.segs;
  return project;
}

function refreshCost(project) {
  project.cost = unitCost(project.cues, project.chars);
  return project.cost;
}

module.exports = {
  OPEN, PARTIAL, COMPLETE, LOCKED, STATUSES, FORMATS, LANGS,
  MAX_CUES, MAX_CHARS, LOW_COVERAGE,
  unitCost, coverageBps, classify, checkFootprint,
  buildProject, snapshot, restore, refreshCost,
};
