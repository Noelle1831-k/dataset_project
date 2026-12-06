"use strict";

const MAX_PROJECTS = 64;
const MAX_CLIPS = 1024;
const MAX_HISTORY = 4096;

function newProject(pid, rows, cols) {
  return { id: pid, rows, cols };
}

function newClip(cid, pid, cell, durationMs, speedBp) {
  return {
    id: cid,
    projectId: pid,
    cell,
    durationMs,
    speedBp,
  };
}

class Store {
  constructor() {
    this.projects = new Map();
    this.clips = new Map();
    this.history = [];
  }

  project(pid) {
    return this.projects.get(pid);
  }

  clip(cid) {
    return this.clips.get(cid);
  }

  projectClips(pid) {
    const found = [];
    for (const clip of this.clips.values()) {
      if (clip.projectId === pid) {
        found.push(clip);
      }
    }
    return found;
  }

  cellOwner(pid, cell) {
    for (const clip of this.clips.values()) {
      if (clip.projectId === pid && clip.cell === cell) {
        return clip;
      }
    }
    return undefined;
  }

  cellCount(project) {
    return project.rows * project.cols;
  }

  hasProjectCapacity() {
    return this.projects.size < MAX_PROJECTS;
  }

  hasClipCapacity() {
    return this.clips.size < MAX_CLIPS;
  }
}

module.exports = {
  MAX_PROJECTS,
  MAX_CLIPS,
  MAX_HISTORY,
  newProject,
  newClip,
  Store,
};
