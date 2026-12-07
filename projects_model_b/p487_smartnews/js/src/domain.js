"use strict";

const { ensureKeys, readInt, readWord, failure } = require("./lexer");

const STATUS_LIVE = "live";
const STATUS_MUTED = "muted";
const ARTICLE_FIELDS = ["id", "topic", "source", "score", "quality", "freshness", "status"];
const ARTICLE_REQUIRED = ["id", "topic", "source", "score", "quality", "freshness"];

function parseStatus(value) {
  const lowered = value.toLowerCase();
  if (lowered !== STATUS_LIVE && lowered !== STATUS_MUTED) return failure("ARG");
  return { ok: true, value: lowered };
}

function buildArticle(fields) {
  const keyError = ensureKeys(fields, ARTICLE_FIELDS, ARTICLE_REQUIRED);
  if (keyError) return failure(keyError);
  const id = readWord(fields, "id");
  const topic = readWord(fields, "topic");
  const source = readWord(fields, "source");
  const score = readInt(fields, "score", 0, 100);
  const quality = readInt(fields, "quality", 0, 100);
  const freshness = readInt(fields, "freshness", 0, 100);
  const readings = [id, topic, source, score, quality, freshness];
  const bad = readings.find((item) => !item.ok);
  if (bad) return bad;
  let status = { ok: true, value: STATUS_LIVE };
  if (Object.prototype.hasOwnProperty.call(fields, "status")) status = parseStatus(fields.status);
  if (!status.ok) return status;
  return {
    ok: true,
    article: {
      id: id.value,
      topic: topic.value,
      source: source.value,
      score: score.value,
      quality: quality.value,
      freshness: freshness.value,
      status: status.value,
    },
  };
}

function patchArticle(article, fields) {
  const keyError = ensureKeys(fields, ARTICLE_FIELDS, ["id"]);
  if (keyError) return failure(keyError);
  const mutable = ["topic", "source", "score", "quality", "freshness", "status"];
  if (!mutable.some((key) => Object.prototype.hasOwnProperty.call(fields, key))) {
    return failure("ARG");
  }
  const result = { ...article };
  if ("topic" in fields) {
    const value = readWord(fields, "topic");
    if (!value.ok) return value;
    result.topic = value.value;
  }
  if ("source" in fields) {
    const value = readWord(fields, "source");
    if (!value.ok) return value;
    result.source = value.value;
  }
  for (const key of ["score", "quality", "freshness"]) {
    if (key in fields) {
      const value = readInt(fields, key, 0, 100);
      if (!value.ok) return value;
      result[key] = value.value;
    }
  }
  if ("status" in fields) {
    const value = parseStatus(fields.status);
    if (!value.ok) return value;
    result.status = value.value;
  }
  return { ok: true, article: result };
}

function buildPref(fields) {
  const keyError = ensureKeys(fields, ["user", "topic", "weight"], ["user", "topic", "weight"]);
  if (keyError) return failure(keyError);
  const user = readWord(fields, "user");
  const topic = readWord(fields, "topic");
  const weight = readInt(fields, "weight", 0, 100);
  const bad = [user, topic, weight].find((item) => !item.ok);
  if (bad) return bad;
  return { ok: true, pref: { user: user.value, topic: topic.value, weight: weight.value } };
}

function parseLimit(fields) {
  return readInt(fields, "limit", 1, 20, false, 5);
}

module.exports = {
  STATUS_LIVE,
  STATUS_MUTED,
  ARTICLE_FIELDS,
  buildArticle,
  patchArticle,
  buildPref,
  parseStatus,
  parseLimit,
};
