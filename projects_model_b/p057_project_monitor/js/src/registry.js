"use strict";

const { CliError } = require("./lexer");

function createRegistry() {
  const projects = new Map();
  return {
    add(project) {
      if (projects.has(project.ident)) {
        throw new CliError("EXISTS");
      }
      projects.set(project.ident, project);
    },
    contains(ident) {
      return projects.has(ident);
    },
    get(ident) {
      const project = projects.get(ident);
      if (project === undefined) {
        throw new CliError("NOT_FOUND");
      }
      return project;
    },
    replace(project) {
      projects.set(project.ident, project);
    },
    restore(project) {
      projects.set(project.ident, project);
    },
    remove(ident) {
      const project = this.get(ident);
      projects.delete(ident);
      return project;
    },
    allProjects() {
      return Array.from(projects.values()).sort((left, right) => {
        if (left.ident < right.ident) {
          return -1;
        }
        if (left.ident > right.ident) {
          return 1;
        }
        return 0;
      });
    },
    count() {
      return projects.size;
    },
  };
}

module.exports = { createRegistry };
