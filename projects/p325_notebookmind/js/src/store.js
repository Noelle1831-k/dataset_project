"use strict";

const IDEA_CAP = 200;
const LINK_CAP = 400;
const HISTORY_CAP = 200;

function newStore() {
  return {
    ideas: new Map(),
    seen: new Set(),
    links: new Map(),
    history: [],
  };
}

function linkKey(left, right) {
  return String(left) + ":" + String(right);
}

function findIdea(store, ideaId) {
  return store.ideas.get(ideaId) || null;
}

function activeCount(store) {
  return store.ideas.size;
}

function createIdea(store, ideaId, page, kind, color, label, weight) {
  if (store.seen.has(ideaId)) {
    return "ERR DUP_ID";
  }
  if (activeCount(store) >= IDEA_CAP) {
    return "ERR CAP";
  }
  store.seen.add(ideaId);
  store.ideas.set(ideaId, { id: ideaId, page, kind, color, label, weight });
  return "OK CREATE " + String(ideaId);
}

function removeIdea(store, ideaId) {
  if (!store.ideas.has(ideaId)) {
    return null;
  }
  const idea = store.ideas.get(ideaId);
  store.ideas.delete(ideaId);
  return idea;
}

function restoreIdea(store, idea) {
  store.seen.add(idea.id);
  store.ideas.set(idea.id, { ...idea });
}

function findLink(store, left, right) {
  const value = store.links.get(linkKey(left, right));
  return value === undefined ? null : value;
}

function addLink(store, left, right, strength) {
  const key = linkKey(left, right);
  const old = store.links.get(key);
  if (old === undefined && store.links.size >= LINK_CAP) {
    return { ok: false, old: null };
  }
  store.links.set(key, strength);
  return { ok: true, old: old === undefined ? null : old };
}

function removeLink(store, left, right) {
  store.links.delete(linkKey(left, right));
}

function setLink(store, left, right, strength) {
  store.links.set(linkKey(left, right), strength);
}

function copyIdea(idea) {
  return { ...idea };
}

module.exports = {
  IDEA_CAP, LINK_CAP, HISTORY_CAP, newStore, linkKey, findIdea, activeCount,
  createIdea, removeIdea, restoreIdea, findLink, addLink, removeLink,
  setLink, copyIdea,
};
