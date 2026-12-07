"use strict";

const { CliError, isIdentifier, isLabel } = require("./lexer");

const COLORS = ["blue", "green", "red", "amber", "violet", "gray"];
const DEFAULT_COLOR = "blue";
const DEFAULT_NODE_WEIGHT = 50;
const DEFAULT_LINK_WEIGHT = 10;
const MIN_WEIGHT = 0;
const MAX_WEIGHT = 100;

function createNode(ident, label, color = DEFAULT_COLOR, weight = DEFAULT_NODE_WEIGHT) {
  if (!isIdentifier(ident) || !isLabel(label)) {
    throw new CliError("BAD_ARG");
  }
  if (!COLORS.includes(color) || weight < MIN_WEIGHT || weight > MAX_WEIGHT) {
    throw new CliError("BAD_ARG");
  }
  return { id: ident, label, color, weight };
}

function createEdge(src, dst, label, weight = DEFAULT_LINK_WEIGHT) {
  if (!isIdentifier(src) || !isIdentifier(dst) || src === dst || !isLabel(label)) {
    throw new CliError("BAD_ARG");
  }
  if (weight < MIN_WEIGHT || weight > MAX_WEIGHT) {
    throw new CliError("BAD_ARG");
  }
  return { src, dst, label, weight };
}

function cloneNode(node) {
  return { id: node.id, label: node.label, color: node.color, weight: node.weight };
}

function cloneEdge(edge) {
  return { src: edge.src, dst: edge.dst, label: edge.label, weight: edge.weight };
}

function edgeKey(edge) {
  return `${edge.src}\t${edge.dst}`;
}

function applyUpdate(node, label, color, weight) {
  if (label !== undefined && !isLabel(label)) {
    throw new CliError("BAD_ARG");
  }
  if (color !== undefined && !COLORS.includes(color)) {
    throw new CliError("BAD_ARG");
  }
  if (weight !== undefined && (weight < MIN_WEIGHT || weight > MAX_WEIGHT)) {
    throw new CliError("BAD_ARG");
  }
  if (label !== undefined) {
    node.label = label;
  }
  if (color !== undefined) {
    node.color = color;
  }
  if (weight !== undefined) {
    node.weight = weight;
  }
}

module.exports = {
  COLORS, DEFAULT_COLOR, DEFAULT_NODE_WEIGHT, DEFAULT_LINK_WEIGHT,
  MIN_WEIGHT, MAX_WEIGHT, createNode, createEdge, cloneNode, cloneEdge,
  edgeKey, applyUpdate
};
