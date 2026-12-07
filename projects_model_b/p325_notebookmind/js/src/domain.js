"use strict";

const { COLORS, TOOLS, WEIGHT_MIN, WEIGHT_MAX, ORDER_MIN, ORDER_MAX } = require("./lexer");

const OUTLIER_BAND = 150;

function resolveTool(text) {
  return TOOLS.indexOf(text) >= 0;
}

function resolveColor(text) {
  return COLORS.indexOf(text) >= 0;
}

function buildNotebook(nbId, title, color) {
  return { nbId, title, color };
}

function buildPage(pageId, nbId, order, title) {
  return { pageId, nbId, order, title };
}

function buildIdea(ideaId, pageId, tool, weight, label, color, seq) {
  return { ideaId, pageId, tool, weight, label, color, seq };
}

function ideaInvariant(idea) {
  if (!resolveTool(idea.tool) || !resolveColor(idea.color)) {
    return false;
  }
  if (idea.weight < WEIGHT_MIN || idea.weight > WEIGHT_MAX) {
    return false;
  }
  return idea.seq >= 1;
}

function pageInvariant(page) {
  return page.order >= ORDER_MIN && page.order <= ORDER_MAX;
}

function cloneNotebook(nb) {
  return buildNotebook(nb.nbId, nb.title, nb.color);
}

function clonePage(page) {
  return buildPage(page.pageId, page.nbId, page.order, page.title);
}

function cloneIdea(idea) {
  return buildIdea(idea.ideaId, idea.pageId, idea.tool, idea.weight,
    idea.label, idea.color, idea.seq);
}

function withUpdates(idea, changes) {
  return buildIdea(
    idea.ideaId,
    idea.pageId,
    Object.prototype.hasOwnProperty.call(changes, "tool") ? changes.tool : idea.tool,
    Object.prototype.hasOwnProperty.call(changes, "weight") ? changes.weight : idea.weight,
    Object.prototype.hasOwnProperty.call(changes, "label") ? changes.label : idea.label,
    Object.prototype.hasOwnProperty.call(changes, "color") ? changes.color : idea.color,
    idea.seq,
  );
}

module.exports = {
  OUTLIER_BAND, resolveTool, resolveColor, buildNotebook, buildPage,
  buildIdea, ideaInvariant, pageInvariant, cloneNotebook, clonePage,
  cloneIdea, withUpdates,
};
