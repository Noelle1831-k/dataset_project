"use strict";

const { findIdea, linkKey } = require("./store");

function ideasOnPage(store, page) {
  const ids = Array.from(store.ideas.keys()).sort((a, b) => a - b);
  const result = [];
  for (const ideaId of ids) {
    const idea = store.ideas.get(ideaId);
    if (page === 0 || idea.page === page) {
      result.push(idea);
    }
  }
  return result;
}

function matchesText(idea, text) {
  if (idea.label.includes(text)) {
    return true;
  }
  if (idea.color.includes(text)) {
    return true;
  }
  return idea.kind.includes(text);
}

function findMatches(store, page, text) {
  const result = [];
  for (const idea of ideasOnPage(store, page)) {
    if (matchesText(idea, text)) {
      result.push(idea);
    }
  }
  return result;
}

function inboundStrength(store, ideaId) {
  let total = 0;
  for (const [key, strength] of store.links.entries()) {
    const split = key.split(":");
    const left = Number(split[0]);
    const right = Number(split[1]);
    if (right !== ideaId) {
      continue;
    }
    if (findIdea(store, left) === null) {
      continue;
    }
    total += strength;
  }
  return total;
}

function activeLinks(store) {
  let count = 0;
  for (const key of store.links.keys()) {
    const split = key.split(":");
    if (findIdea(store, Number(split[0])) && findIdea(store, Number(split[1]))) {
      count += 1;
    }
  }
  return count;
}

module.exports = {
  ideasOnPage, matchesText, findMatches, inboundStrength, activeLinks, linkKey,
};
