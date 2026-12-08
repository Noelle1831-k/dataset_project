"use strict";

function createRegistry() {
  const items = new Map();

  return {
    get(projectId) {
      const project = items.get(projectId);
      return project === undefined ? null : project;
    },
    add(project) {
      if (items.has(project.projectId)) return false;
      items.set(project.projectId, project);
      return true;
    },
    replace(project) {
      if (!items.has(project.projectId)) return false;
      items.set(project.projectId, project);
      return true;
    },
    remove(projectId) {
      if (!items.has(projectId)) return false;
      items.delete(projectId);
      return true;
    },
    all() {
      return [...items.values()].sort((left, right) => {
        if (left.projectId < right.projectId) return -1;
        if (left.projectId > right.projectId) return 1;
        return 0;
      });
    },
    replaceAll(projects) {
      items.clear();
      for (const project of projects) items.set(project.projectId, project);
    },
    count() {
      return items.size;
    },
  };
}

module.exports = { createRegistry };
