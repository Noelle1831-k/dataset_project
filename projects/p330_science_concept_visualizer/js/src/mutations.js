"use strict";

const parser = require("./parser");
const { Scene } = require("./store");

const UPD_FIELDS = ["duration", "layers", "complexity", "title", "tags", "domain"];

function addScene(store, hist, args) {
  if (args.length !== 7) {
    return "ERR BAD_ARGS";
  }
  const [sid, domainTok, title, durTok, layTok, cmpTok, tagsTok] = args;
  if (!parser.isValidId(sid)) {
    return "ERR BAD_ID";
  }
  if (store.has(sid)) {
    return "ERR DUP_ID";
  }
  const domain = parser.normalizeDomain(domainTok);
  if (domain === null) {
    return "ERR BAD_DOMAIN";
  }
  if (!parser.isWord(title, parser.TITLE_MAX_LEN)) {
    return "ERR BAD_TITLE";
  }
  const [duration, durErr] = parser.intInRange(durTok, 100, 600000);
  if (durErr !== null) {
    return "ERR " + durErr;
  }
  const [layers, layErr] = parser.intInRange(layTok, 1, 64);
  if (layErr !== null) {
    return "ERR " + layErr;
  }
  const [complexity, cmpErr] = parser.intInRange(cmpTok, 0, 10000);
  if (cmpErr !== null) {
    return "ERR " + cmpErr;
  }
  const tags = parser.splitTags(tagsTok);
  if (tags === null) {
    return "ERR BAD_TAGS";
  }
  hist.record(store);
  const scene = new Scene(sid, domain, title, duration, layers, complexity, tags);
  store.put(scene);
  return "OK ADD " + sid + " " + scene.revision;
}

function updateScene(store, hist, args) {
  if (args.length !== 3) {
    return "ERR BAD_ARGS";
  }
  const [sid, field, value] = args;
  if (!parser.isValidId(sid)) {
    return "ERR BAD_ID";
  }
  const scene = store.get(sid);
  if (scene === undefined) {
    return "ERR NO_ID";
  }
  if (!UPD_FIELDS.includes(field)) {
    return "ERR BAD_FIELD";
  }
  let num = null;
  let tags = null;
  let domain = null;
  if (field === "duration" || field === "layers" || field === "complexity") {
    const bounds = field === "duration" ? [100, 600000]
      : field === "layers" ? [1, 64] : [0, 10000];
    const result = parser.intInRange(value, bounds[0], bounds[1]);
    num = result[0];
    const err = result[1];
    if (err !== null) {
      return "ERR " + err;
    }
  } else if (field === "domain") {
    domain = parser.normalizeDomain(value);
    if (domain === null) {
      return "ERR BAD_DOMAIN";
    }
  } else if (field === "title") {
    if (!parser.isWord(value, parser.TITLE_MAX_LEN)) {
      return "ERR BAD_TITLE";
    }
  } else {
    tags = parser.splitTags(value);
    if (tags === null) {
      return "ERR BAD_TAGS";
    }
  }
  hist.record(store);
  if (field === "duration") {
    scene.duration = num;
  } else if (field === "layers") {
    scene.layers = num;
  } else if (field === "complexity") {
    scene.complexity = num;
  } else if (field === "domain") {
    scene.domain = domain;
  } else if (field === "title") {
    scene.title = value;
  } else {
    scene.tags = tags;
  }
  scene.revision += 1;
  return "OK UPD " + sid + " " + scene.revision;
}

function deleteScene(store, hist, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARGS";
  }
  const sid = args[0];
  if (!parser.isValidId(sid)) {
    return "ERR BAD_ID";
  }
  if (!store.has(sid)) {
    return "ERR NO_ID";
  }
  hist.record(store);
  store.remove(sid);
  return "OK DEL " + sid;
}

function linkScenes(store, hist, args) {
  if (args.length !== 3) {
    return "ERR BAD_ARGS";
  }
  const [a, b, weightTok] = args;
  if (!parser.isValidId(a) || !parser.isValidId(b)) {
    return "ERR BAD_ID";
  }
  if (!store.has(a) || !store.has(b)) {
    return "ERR NO_ID";
  }
  if (a === b) {
    return "ERR BAD_LINK";
  }
  const [weight, err] = parser.intInRange(weightTok, 1, 1000);
  if (err !== null) {
    return "ERR " + err;
  }
  const key = store.edgeKey(a, b);
  if (store.edges.get(key) === weight) {
    return "ERR BAD_LINK";
  }
  hist.record(store);
  store.setEdge(a, b, weight);
  return "OK LINK " + a + " " + b + " " + weight;
}

module.exports = { addScene, updateScene, deleteScene, linkScenes, UPD_FIELDS };
