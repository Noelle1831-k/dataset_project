"use strict";

const STATUS_RAW = "RAW";
const GRADE_CLEAN = "CLEAN";
const GRADE_WARN = "WARN";
const GRADE_COMPLEX = "COMPLEX";
const VALID_GRADES = [GRADE_CLEAN, GRADE_WARN, GRADE_COMPLEX, STATUS_RAW];
const LANGS = ["py", "js", "cpp", "c"];

function classify(score) {
  if (score >= 80) return GRADE_CLEAN;
  if (score >= 50) return GRADE_WARN;
  return GRADE_COMPLEX;
}

function cloneDocument(record) {
  return {
    ident: record.ident,
    lang: record.lang,
    indent: record.indent,
    code: record.code,
    revision: record.revision,
    status: record.status,
    score: record.score,
    lines: record.lines,
    depth: record.depth,
    grade: record.grade,
  };
}

function validate(record) {
  if (!record.ident || record.ident.length > 16) throw new Error("id");
  if (!LANGS.includes(record.lang)) throw new Error("lang");
  if (record.indent < 2 || record.indent > 8) throw new Error("indent");
  if (!record.code || record.code.length > 160) throw new Error("code");
  if (record.revision < 1) throw new Error("revision");
  return record;
}

function buildDocument(ident, lang, indent, code) {
  const record = {
    ident, lang, indent, code, revision: 1, status: STATUS_RAW,
    score: 0, lines: 0, depth: 0, grade: STATUS_RAW,
  };
  return validate(record);
}

function updateDocument(record, code, indent) {
  const nextCode = code === null || code === undefined ? record.code : code;
  const nextIndent = indent === null || indent === undefined ? record.indent : indent;
  if (nextIndent < 2 || nextIndent > 8) throw new Error("indent");
  if (!nextCode || nextCode.length > 160) throw new Error("code");
  record.code = nextCode;
  record.indent = nextIndent;
  record.revision += 1;
  record.status = STATUS_RAW;
  record.score = 0;
  record.lines = 0;
  record.depth = 0;
  record.grade = STATUS_RAW;
  return validate(record);
}

function isFormatted(record) {
  return record.status === "FORMATTED";
}

module.exports = {
  STATUS_RAW, GRADE_CLEAN, GRADE_WARN, GRADE_COMPLEX, VALID_GRADES,
  classify, cloneDocument, validate, buildDocument, updateDocument, isFormatted,
};
