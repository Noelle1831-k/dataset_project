"use strict";

const { cloneProject } = require("./domain");

function createJournal() {
  const snapshots = [];

  return {
    record(projects) {
      snapshots.push(projects.map((project) => cloneProject(project)));
    },
    undo(steps) {
      if (steps <= 0 || snapshots.length === 0) {
        return { restore: null, applied: 0 };
      }
      const applied = Math.min(steps, snapshots.length);
      let restore = null;
      for (let index = 0; index < applied; index += 1) {
        restore = snapshots.pop();
      }
      return { restore, applied };
    },
    depth() {
      return snapshots.length;
    },
  };
}

module.exports = { createJournal };
