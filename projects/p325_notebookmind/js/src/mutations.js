"use strict";

const { parseStrict } = require("./parser");
const {
  HISTORY_CAP, copyIdea, createIdea, findIdea, removeIdea, addLink,
  findLink,
} = require("./store");

function remember(store, entry) {
  while (store.history.length >= HISTORY_CAP) {
    store.history.shift();
  }
  store.history.push(entry);
}

function changeIdea(store, idea, field, value) {
  if (field === "page") {
    idea.page = parseStrict(value, 1, 999);
  } else if (field === "kind") {
    idea.kind = value;
  } else if (field === "color") {
    idea.color = value;
  } else if (field === "label") {
    idea.label = value;
  } else if (field === "weight") {
    idea.weight = parseStrict(value, 1, 100);
  } else {
    return false;
  }
  return true;
}

function doCreate(store, ideaId, page, kind, color, label, weight) {
  const result = createIdea(store, ideaId, page, kind, color, label, weight);
  if (!result.startsWith("OK")) {
    return result;
  }
  const idea = findIdea(store, ideaId);
  remember(store, { action: "CREATE", idea: copyIdea(idea) });
  return result;
}

function doUpdate(store, ideaId, field, value) {
  const idea = findIdea(store, ideaId);
  if (idea === null) {
    return "ERR NO_ID";
  }
  const old = copyIdea(idea);
  if (!changeIdea(store, idea, field, value)) {
    return "ERR FIELD";
  }
  remember(store, { action: "UPDATE", old });
  return "OK UPDATE " + String(ideaId) + " " + field;
}

function doDelete(store, ideaId) {
  const idea = findIdea(store, ideaId);
  if (idea === null) {
    return "ERR NO_ID";
  }
  const removed = removeIdea(store, ideaId);
  remember(store, { action: "DELETE", idea: copyIdea(removed) });
  return "OK DELETE " + String(ideaId);
}

function doLink(store, left, right, strength) {
  if (findIdea(store, left) === null || findIdea(store, right) === null) {
    return "ERR NO_ID";
  }
  if (left === right) {
    return "ERR SELF";
  }
  const old = findLink(store, left, right);
  const added = addLink(store, left, right, strength);
  if (!added.ok) {
    return "ERR CAP";
  }
  remember(store, {
    action: "LINK", left, right, old, existed: old !== null,
  });
  return "OK LINK " + [left, right, strength].join(" ");
}

module.exports = {
  remember, changeIdea, doCreate, doUpdate, doDelete, doLink,
};
