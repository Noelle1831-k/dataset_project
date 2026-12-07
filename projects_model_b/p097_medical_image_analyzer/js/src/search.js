"use strict";

const { MODALITIES, REGIONS, gradeFor, statusOf, studyScore } = require("./domain");
const { decodeUInt } = require("./lexer");

function compareByScore(left, right) {
  const delta = studyScore(right) - studyScore(left);
  if (delta !== 0) return delta;
  if (left.ident < right.ident) return -1;
  if (left.ident > right.ident) return 1;
  return 0;
}

function parseFilter(fields) {
  const criteria = {};
  if ("modality" in fields) {
    if (!MODALITIES.includes(fields.modality)) return { criteria: null, error: "ERR ARG" };
    criteria.modality = fields.modality;
  }
  if ("region" in fields) {
    if (!REGIONS.includes(fields.region)) return { criteria: null, error: "ERR ARG" };
    criteria.region = fields.region;
  }
  if ("status" in fields) {
    if (!["REGISTERED", "ANALYZED"].includes(fields.status)) {
      return { criteria: null, error: "ERR ARG" };
    }
    criteria.status = fields.status;
  }
  for (const key of ["minScore", "maxScore"]) {
    if (key in fields) {
      const value = decodeUInt(fields[key]);
      if (value === null) return { criteria: null, error: "ERR ARG" };
      criteria[key] = value;
    }
  }
  const low = criteria.minScore === undefined ? 0 : criteria.minScore;
  const high = criteria.maxScore === undefined ? 9999 : criteria.maxScore;
  if (low > high) return { criteria: null, error: "ERR RANGE" };
  return { criteria, error: null };
}

function matches(study, criteria) {
  const score = studyScore(study);
  if (criteria.modality !== undefined && study.modality !== criteria.modality) return false;
  if (criteria.region !== undefined && study.region !== criteria.region) return false;
  if (criteria.status !== undefined && statusOf(study) !== criteria.status) return false;
  if (criteria.minScore !== undefined && score < criteria.minScore) return false;
  if (criteria.maxScore !== undefined && score > criteria.maxScore) return false;
  return true;
}

function filterStudies(registry, fields) {
  const parsed = parseFilter(fields);
  if (parsed.error !== null) return [parsed.error];
  const found = registry.studies().filter((study) => matches(study, parsed.criteria));
  found.sort(compareByScore);
  const lines = [`OK FILTER count=${found.length}`];
  for (const study of found) {
    const score = studyScore(study);
    lines.push(
      `STUDY id=${study.ident} modality=${study.modality} region=${study.region} ` +
        `quality=${study.quality} score=${score} grade=${gradeFor(score)} status=${statusOf(study)}`
    );
  }
  return lines;
}

function leaderboard(registry, top, fields) {
  const parsed = parseFilter(fields);
  if (parsed.error !== null) return [parsed.error];
  const candidates = registry.studies().filter((study) => matches(study, parsed.criteria));
  if (candidates.length === 0) return ["ERR EMPTY"];
  candidates.sort(compareByScore);
  const shown = candidates.slice(0, top);
  const lines = [`OK LEADERBOARD count=${shown.length}`];
  shown.forEach((study, index) => {
    const score = studyScore(study);
    lines.push(
      `RANK n=${index + 1} id=${study.ident} modality=${study.modality} ` +
        `score=${score} grade=${gradeFor(score)}`
    );
  });
  return lines;
}

module.exports = { parseFilter, filterStudies, leaderboard, compareByScore };
