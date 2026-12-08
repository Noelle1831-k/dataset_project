"use strict";

const WEIGHTS = { indent: 12, naming: 18, unused: 25, docs: 30 };
const GRADE_CUTOFFS = [["A", 9300], ["B", 8500], ["C", 7500], ["D", 6000]];
const STATUSES = ["PENDING", "CLEAN", "REVIEW", "BLOCK"];
const FIELD_ORDER = ["indent", "naming", "unused", "docs"];

function createRecord(fileId, path, lang, lines) {
  return {
    file_id: fileId,
    path,
    lang,
    lines,
    indent: 0,
    naming: 0,
    unused: 0,
    docs: 0,
    score: -1,
    grade: "-",
    status: "PENDING",
    audits: 0,
  };
}

function cloneRecord(record) {
  return { ...record };
}

function gradeFor(score) {
  for (const [grade, cutoff] of GRADE_CUTOFFS) {
    if (score >= cutoff) return grade;
  }
  return "F";
}

function statusFor(score, indent, naming, unused, docs) {
  if (indent === 0 && naming === 0 && unused === 0 && docs === 0) return "CLEAN";
  if (score < 7000) return "BLOCK";
  return "REVIEW";
}

function applyAudit(record, counts) {
  FIELD_ORDER.forEach((field, index) => {
    record[field] = counts[index];
  });
  let weighted = 0;
  FIELD_ORDER.forEach((field, index) => {
    weighted += WEIGHTS[field] * counts[index];
  });
  const rawPenalty = Math.floor((weighted * 100) / record.lines);
  const penalty = Math.min(10000, rawPenalty);
  record.score = 10000 - penalty;
  record.grade = gradeFor(record.score);
  record.status = statusFor(record.score, ...counts);
  record.audits += 1;
  return record;
}

module.exports = {
  WEIGHTS, GRADE_CUTOFFS, STATUSES, FIELD_ORDER, createRecord, cloneRecord, gradeFor, statusFor, applyAudit,
};
