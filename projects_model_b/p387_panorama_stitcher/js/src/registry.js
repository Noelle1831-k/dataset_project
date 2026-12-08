"use strict";

const { copyFrame, copyProject, MAX_FRAMES, MAX_PROJECTS } = require("./domain");

function createRegistry() {
  const frames = new Map();
  const frameOrder = [];
  const projects = new Map();
  const projectOrder = [];

  function frameCount() {
    return frameOrder.length;
  }

  function projectCount() {
    return projectOrder.length;
  }

  function addFrame(frame) {
    if (frames.has(frame.fid)) return "EXISTS";
    if (frameOrder.length >= MAX_FRAMES) return "LIMIT";
    frames.set(frame.fid, frame);
    frameOrder.push(frame.fid);
    return null;
  }

  function getFrame(fid) {
    return frames.has(fid) ? frames.get(fid) : undefined;
  }

  function removeFrame(fid) {
    if (!frames.has(fid)) return "NOT_FOUND";
    frames.delete(fid);
    const keep = [];
    for (const item of frameOrder) {
      if (item !== fid) keep.push(item);
    }
    frameOrder.length = 0;
    for (const item of keep) frameOrder.push(item);
    return null;
  }

  function addProject(project) {
    if (projects.has(project.pid)) return "EXISTS";
    if (projectOrder.length >= MAX_PROJECTS) return "LIMIT";
    projects.set(project.pid, project);
    projectOrder.push(project.pid);
    return null;
  }

  function getProject(pid) {
    return projects.has(pid) ? projects.get(pid) : undefined;
  }

  function framesList() {
    return frameOrder.map((fid) => frames.get(fid));
  }

  function projectsList() {
    return projectOrder.map((pid) => projects.get(pid));
  }

  function snapshot() {
    return {
      frames: framesList().map((frame) => copyFrame(frame)),
      projects: projectsList().map((project) => copyProject(project)),
    };
  }

  function restore(state) {
    frames.clear();
    frameOrder.length = 0;
    for (const frame of state.frames) {
      frames.set(frame.fid, copyFrame(frame));
      frameOrder.push(frame.fid);
    }
    projects.clear();
    projectOrder.length = 0;
    for (const project of state.projects) {
      projects.set(project.pid, copyProject(project));
      projectOrder.push(project.pid);
    }
  }

  return {
    frameCount,
    projectCount,
    addFrame,
    getFrame,
    removeFrame,
    addProject,
    getProject,
    framesList,
    projectsList,
    snapshot,
    restore,
    frameIds: () => frameOrder.slice(),
    projectIds: () => projectOrder.slice(),
  };
}

module.exports = { createRegistry };
