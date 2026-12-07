"use strict";

const KINDS = {
  doc: ["docx", "pdf"],
  sheet: ["xlsx", "csv"],
  slide: ["pptx", "pdf"],
  image: ["png", "jpg"]
};
const FORMATS = ["docx", "pdf", "xlsx", "csv", "pptx", "png", "jpg"];
const STATUSES = ["queued", "converted", "failed"];
const PROFILES = { fast: -80, balanced: 0, quality: 120 };
const BASE_SCORE = { doc: 800, sheet: 850, slide: 780, image: 900 };

function validKind(kind) {
  return Object.prototype.hasOwnProperty.call(KINDS, kind);
}

function validFormat(kind, format) {
  return validKind(kind) && KINDS[kind].includes(format);
}

function buildRecord(id, kind, src, dst, size, priority) {
  return {
    id, kind, src, dst, size, priority,
    status: "queued", score: 0, attempts: 0
  };
}

function computeScore(kind, size, profile) {
  const efficiency = Math.max(0, 100 - Math.floor(size / 1000));
  const total = BASE_SCORE[kind] + PROFILES[profile] + efficiency;
  return Math.max(0, Math.min(1000, total));
}

module.exports = { KINDS, FORMATS, STATUSES, PROFILES, BASE_SCORE,
  validKind, validFormat, buildRecord, computeScore };
