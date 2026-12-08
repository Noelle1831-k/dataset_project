"use strict";

const FIELDS = ["complexity", "duplication", "coverage", "style"];
const LIMITS = {
  complexity: [0, 1000],
  duplication: [0, 10000],
  coverage: [0, 10000],
  style: [0, 10000],
};

function makeProject(projectId, values) {
  return {
    projectId,
    complexity: values.complexity,
    duplication: values.duplication,
    coverage: values.coverage,
    style: values.style,
  };
}

function fieldValue(project, fieldName) {
  return project[fieldName];
}

function fieldBounds(fieldName) {
  return Object.prototype.hasOwnProperty.call(LIMITS, fieldName)
    ? LIMITS[fieldName]
    : null;
}

function inBounds(fieldName, value) {
  const bounds = fieldBounds(fieldName);
  return bounds !== null && value >= bounds[0] && value <= bounds[1];
}

function withField(project, fieldName, value) {
  if (!inBounds(fieldName, value)) throw new Error("metric outside field bounds");
  const copy = { ...project };
  copy[fieldName] = value;
  return copy;
}

function cloneProject(project) {
  return { ...project };
}

module.exports = {
  FIELDS,
  LIMITS,
  makeProject,
  fieldValue,
  fieldBounds,
  inBounds,
  withField,
  cloneProject,
};
