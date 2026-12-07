"use strict";

const { createArticle, validArticle } = require("./domain");
const { isSlug, parseInteger } = require("./lexer");

function exactKeys(fields, required, optional = []) {
  const keys = Object.keys(fields);
  const expected = required.concat(optional);
  return keys.length === expected.length
    && expected.every((key) => Object.prototype.hasOwnProperty.call(fields, key));
}

function createOperations(registry, journal) {
  const preferences = {};

  function save() {
    journal.capture(registry, preferences);
  }

  function publish(fields) {
    if (!exactKeys(fields, ["id", "topic", "source", "quality", "length"])) {
      return ["ERR ARGS"];
    }
    const { id, topic, source } = fields;
    if (!isSlug(id) || !isSlug(topic) || !isSlug(source)) {
      return ["ERR VALUE"];
    }
    const quality = parseInteger(fields.quality, 0, 100);
    const length = parseInteger(fields.length, 1, 100000);
    if (quality === null || length === null) {
      return ["ERR VALUE"];
    }
    if (registry.get(id) !== undefined) {
      return ["ERR EXISTS"];
    }
    const article = createArticle(id, topic, source, quality, length);
    if (!validArticle(article)) {
      return ["ERR VALUE"];
    }
    save();
    registry.add(article);
    return [`OK PUBLISH id=${id} seq=${article.seq}`];
  }

  function revise(fields) {
    const allowed = ["id", "topic", "source", "quality", "length"];
    const keys = Object.keys(fields);
    if (!keys.includes("id") || keys.length === 1
        || keys.some((key) => !allowed.includes(key))) {
      return ["ERR ARGS"];
    }
    const article = registry.get(fields.id);
    if (!isSlug(fields.id)) {
      return ["ERR VALUE"];
    }
    if (article === undefined) {
      return ["ERR NOT_FOUND"];
    }
    const topic = fields.topic ?? article.topic;
    const source = fields.source ?? article.source;
    let quality = article.quality;
    let length = article.length;
    if (fields.topic !== undefined && !isSlug(topic)) {
      return ["ERR VALUE"];
    }
    if (fields.source !== undefined && !isSlug(source)) {
      return ["ERR VALUE"];
    }
    if (fields.quality !== undefined) {
      quality = parseInteger(fields.quality, 0, 100);
      if (quality === null) {
        return ["ERR VALUE"];
      }
    }
    if (fields.length !== undefined) {
      length = parseInteger(fields.length, 1, 100000);
      if (length === null) {
        return ["ERR VALUE"];
      }
    }
    save();
    article.topic = topic;
    article.source = source;
    article.quality = quality;
    article.length = length;
    return [`OK REVISE id=${fields.id} quality=${quality} length=${length}`];
  }

  function retract(fields) {
    if (!exactKeys(fields, ["id"])) {
      return ["ERR ARGS"];
    }
    if (!isSlug(fields.id)) {
      return ["ERR VALUE"];
    }
    const article = registry.get(fields.id);
    if (article === undefined) {
      return ["ERR NOT_FOUND"];
    }
    save();
    registry.remove(fields.id);
    return [`OK RETRACT id=${fields.id}`];
  }

  function setPreference(fields) {
    if (!exactKeys(fields, ["topic", "weight"])) {
      return ["ERR ARGS"];
    }
    if (!isSlug(fields.topic)) {
      return ["ERR VALUE"];
    }
    const weight = parseInteger(fields.weight, 0, 100);
    if (weight === null) {
      return ["ERR VALUE"];
    }
    save();
    preferences[fields.topic] = weight;
    return [`OK PREF topic=${fields.topic} weight=${weight}`];
  }

  return { registry, journal, preferences, publish, revise, retract, setPreference };
}

module.exports = { createOperations };
