"use strict";
const { assembleProject } = require("./domain");

function createRegistry() {
  let clips = Object.create(null);
  let projects = Object.create(null);
  function addClip(clip) { clips[clip.id] = clip; }
  function getClip(cid) { return clips[cid] || undefined; }
  function addProject(project) { projects[project.id] = project; }
  function getProject(pid) { return projects[pid] || undefined; }
  function projectsUsing(cid) {
    return Object.keys(projects).filter((pid) => projects[pid].clipIds.includes(cid));
  }
  function removeClip(cid) { delete clips[cid]; }
  function rebuild(only) {
    const ids = only === undefined ? Object.keys(projects) : only.filter((pid) => projects[pid]);
    for (const pid of ids) {
      const project = projects[pid];
      projects[pid] = assembleProject(
        pid, project.clipIds, project.mode, project.requested, clips);
    }
    return ids.length;
  }
  function restore(snapshot) {
    clips = Object.assign(Object.create(null), snapshot.clips);
    projects = Object.assign(Object.create(null), snapshot.projects);
  }
  return {
    getClips: () => clips, getProjects: () => projects, addClip, getClip,
    addProject, getProject, projectsUsing, removeClip, rebuild, restore,
    counts: () => [Object.keys(clips).length, Object.keys(projects).length],
  };
}

module.exports = { createRegistry };
