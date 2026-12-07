"use strict";

function domainError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function categoryValid(category) {
  if (typeof category !== "string" || category.length < 1) return false;
  if (category.length > 32 || !/^[a-z]/.test(category)) return false;
  return /^[a-z][a-z0-9_]*$/.test(category);
}

function buildRecord(id, path, size, category) {
  if (!Number.isInteger(id) || id < 1 || id > 999999) {
    throw domainError("ARG");
  }
  if (!Number.isInteger(size) || size < 0 || size > 2147483647) {
    throw domainError("ARG");
  }
  if (!path || path.length > 64 || /\s/.test(path)) throw domainError("ARG");
  if (!categoryValid(category)) throw domainError("ARG");
  return { id, path, size, category };
}

function describe(record) {
  return "id=" + record.id + " path=" + record.path + " size=" +
    record.size + " category=" + record.category;
}

function compareRecords(left, right) {
  if (left.size !== right.size) return right.size - left.size;
  return left.id - right.id;
}

module.exports = { buildRecord, describe, compareRecords, categoryValid,
  domainError };
