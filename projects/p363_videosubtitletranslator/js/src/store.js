'use strict';

const MAX_PROJECTS = 32;
const MAX_CUES = 96;
const MAX_TRANS = 4;
const MAX_HISTORY = 6;

function createCue(idx, start, end, text) {
  return {
    idx,
    start,
    end,
    text,
    tr: new Map()
  };
}

function translation(cue, lang) {
  return cue.tr.get(lang);
}

function createProject(pid, src, dst, duration) {
  return {
    pid,
    src,
    dst,
    duration,
    nextIdx: 1,
    cues: [],
    history: [],
    byIdx: new Map()
  };
}

function findCue(project, idx) {
  return project.byIdx.get(idx);
}

function addCue(project, start, end, text) {
  const cue = createCue(project.nextIdx, start, end, text);
  project.nextIdx += 1;
  project.cues.push(cue);
  project.byIdx.set(cue.idx, cue);
  return cue;
}

function removeCue(project, cue) {
  const position = project.cues.indexOf(cue);
  if (position >= 0) {
    project.cues.splice(position, 1);
  }
  project.byIdx.delete(cue.idx);
}

function exportState(project) {
  const rows = project.cues.map((cue) => [
    cue.idx,
    cue.start,
    cue.end,
    cue.text,
    new Map(cue.tr)
  ]);
  return [project.nextIdx, rows];
}

function restoreState(project, state) {
  const [nextIdx, rows] = state;
  project.nextIdx = nextIdx;
  project.cues = [];
  project.byIdx = new Map();
  for (const row of rows) {
    const [idx, start, end, text, tr] = row;
    const cue = createCue(idx, start, end, text);
    cue.tr = new Map(tr);
    project.cues.push(cue);
    project.byIdx.set(idx, cue);
  }
}

function createStore() {
  return { projects: new Map() };
}

function getProject(store, pid) {
  return store.projects.get(pid);
}

function createProjectEntry(store, pid, src, dst, duration) {
  if (store.projects.size >= MAX_PROJECTS) {
    return [null, 'CAPACITY'];
  }
  if (store.projects.has(pid)) {
    return [null, 'EXISTS'];
  }
  const project = createProject(pid, src, dst, duration);
  store.projects.set(pid, project);
  return [project, null];
}

module.exports = {
  MAX_PROJECTS,
  MAX_CUES,
  MAX_TRANS,
  MAX_HISTORY,
  createCue,
  translation,
  createProject,
  findCue,
  addCue,
  removeCue,
  exportState,
  restoreState,
  createStore,
  getProject,
  createProjectEntry
};
