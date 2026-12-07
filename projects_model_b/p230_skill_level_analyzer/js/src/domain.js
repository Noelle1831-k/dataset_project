"use strict";

// Pure rating arithmetic and skill-record construction.
const READY = "READY";
const TRAINING = "TRAINING";
const BLOCKED = "BLOCKED";
const READY_LIMIT = 350;
const TRAINING_LIMIT = 650;
const OUTLIER_MARGIN = 200;

function computeScore(attr, complexity, progression) {
  return 100 + 3 * attr + 40 * complexity + 2 * (100 - progression);
}

function statusFor(score) {
  if (score <= READY_LIMIT) return READY;
  if (score <= TRAINING_LIMIT) return TRAINING;
  return BLOCKED;
}

function makeSkill(skill, attr, complexity, progression) {
  if (!skill) return null;
  if (attr < 0 || attr > 100) return null;
  if (complexity < 1 || complexity > 10) return null;
  if (progression < 0 || progression > 100) return null;
  return { skill, attr, complexity, progression };
}

function cloneSkill(skill) {
  return {
    skill: skill.skill,
    attr: skill.attr,
    complexity: skill.complexity,
    progression: skill.progression,
  };
}

function scoreOf(skill) {
  return computeScore(skill.attr, skill.complexity, skill.progression);
}

function statusOf(skill) {
  return statusFor(scoreOf(skill));
}

function withChanges(skill, attr, complexity, progression) {
  return {
    skill: skill.skill,
    attr: attr === null ? skill.attr : attr,
    complexity: complexity === null ? skill.complexity : complexity,
    progression: progression === null ? skill.progression : progression,
  };
}

module.exports = {
  READY,
  TRAINING,
  BLOCKED,
  OUTLIER_MARGIN,
  computeScore,
  statusFor,
  makeSkill,
  cloneSkill,
  scoreOf,
  statusOf,
  withChanges,
};
