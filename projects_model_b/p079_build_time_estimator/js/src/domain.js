"use strict";

const FAST_LIMIT = 60;
const NORMAL_LIMIT = 180;
const STATUSES = ["FAST", "NORMAL", "SLOW"];

function ceilDiv(numerator, denominator) {
  return Math.floor((numerator + denominator - 1) / denominator);
}

function estimate(project) {
  const compile = ceilDiv(project.loc * project.complexity, 1000);
  const link = project.modules * 3;
  const coordination = ceilDiv(project.modules * 8, project.team);
  const total = 5 + compile + link + coordination;
  return { compile, link, coordination, total };
}

function statusFor(total) {
  if (total <= FAST_LIMIT) {
    return "FAST";
  }
  if (total <= NORMAL_LIMIT) {
    return "NORMAL";
  }
  return "SLOW";
}

function createProject(ident, fields) {
  return {
    ident,
    modules: fields.modules,
    loc: fields.loc,
    complexity: fields.complexity,
    team: fields.team,
  };
}

function changeProject(project, fields) {
  return { ...project, ...fields };
}

function checkInvariants(project) {
  if (project.modules < 1 || project.modules > 100000) {
    return "BAD_VALUE";
  }
  if (project.loc < 0 || project.loc > 10000000) {
    return "BAD_VALUE";
  }
  if (project.complexity < 1 || project.complexity > 1000) {
    return "BAD_VALUE";
  }
  if (project.team < 1 || project.team > 100000) {
    return "BAD_VALUE";
  }
  return null;
}

module.exports = {
  FAST_LIMIT,
  NORMAL_LIMIT,
  STATUSES,
  ceilDiv,
  estimate,
  statusFor,
  createProject,
  changeProject,
  checkInvariants,
};
