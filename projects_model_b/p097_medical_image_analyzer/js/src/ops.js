"use strict";

const { STATUS_REGISTERED, STATUS_ANALYZED } = require("./domain");
const { decodeId, decodeUInt, onlyKeys } = require("./lexer");
const {
  LESION_TYPES,
  MAX_LESIONS,
  MODALITIES,
  REGIONS,
  alertsFor,
  createLesion,
  createStudy,
  gradeFor,
  studyScore,
} = require("./domain");

function createEngine(registry, journal) {
  function register(fields) {
    if (!onlyKeys(fields, ["id", "modality", "region", "quality"])) {
      return ["ERR SYNTAX"];
    }
    const ident = decodeId(fields.id);
    const modality = MODALITIES.includes(fields.modality) ? fields.modality : null;
    const region = REGIONS.includes(fields.region) ? fields.region : null;
    const quality = decodeUInt(fields.quality);
    if (ident === null || modality === null || region === null || quality === null) {
      return ["ERR ARG"];
    }
    if (quality > 100) return ["ERR RANGE"];
    if (registry.has(ident)) return ["ERR DUPLICATE"];
    journal.record(registry);
    registry.add(createStudy(ident, modality, region, quality));
    return [`OK REGISTER id=${ident}`];
  }

  function find(fields) {
    if (!onlyKeys(fields, ["id", "type", "size", "confidence"])) {
      return ["ERR SYNTAX"];
    }
    const ident = decodeId(fields.id);
    const kind = LESION_TYPES.includes(fields.type) ? fields.type : null;
    const size = decodeUInt(fields.size);
    const confidence = decodeUInt(fields.confidence);
    if (ident === null || kind === null || size === null || confidence === null) {
      return ["ERR ARG"];
    }
    if (size < 1 || size > 200 || confidence > 10000) return ["ERR RANGE"];
    const study = registry.get(ident);
    if (study === undefined) return ["ERR NOT_FOUND"];
    if (study.lesions.length >= MAX_LESIONS) return ["ERR LIMIT"];
    journal.record(registry);
    study.lesions.push(createLesion(kind, size, confidence));
    study.analyzed = false;
    const score = studyScore(study);
    return [`OK FIND id=${ident} lesions=${study.lesions.length} score=${score} grade=${gradeFor(score)}`];
  }

  function analyze(fields) {
    if (!onlyKeys(fields, ["id"])) return ["ERR SYNTAX"];
    const ident = decodeId(fields.id);
    if (ident === null) return ["ERR ARG"];
    const study = registry.get(ident);
    if (study === undefined) return ["ERR NOT_FOUND"];
    journal.record(registry);
    study.analyzed = true;
    const score = studyScore(study);
    return [
      `OK ANALYZE id=${ident} lesions=${study.lesions.length} score=${score} ` +
        `grade=${gradeFor(score)} alerts=${alertsFor(study)}`,
    ];
  }

  function remove(fields) {
    if (!onlyKeys(fields, ["id"])) return ["ERR SYNTAX"];
    const ident = decodeId(fields.id);
    if (ident === null) return ["ERR ARG"];
    if (!registry.has(ident)) return ["ERR NOT_FOUND"];
    journal.record(registry);
    registry.remove(ident);
    return [`OK REMOVE id=${ident} remaining=${registry.count()}`];
  }

  return { register, find, analyze, remove, statuses: [STATUS_REGISTERED, STATUS_ANALYZED] };
}

module.exports = { createEngine };
