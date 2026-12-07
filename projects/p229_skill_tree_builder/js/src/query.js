"use strict";

const parser = require("./parser");
const mutations = require("./mutations");
const ranking = require("./ranking");

function formatNode(node) {
  const learned = node.learned ? 1 : 0;
  return "NODE " + node.id + " " + node.name + " " + node.cost + " " +
    node.power + " " + node.prereq + " " + learned;
}

function scanAll(state) {
  const nodes = Array.from(state.nodes.values());
  nodes.sort((a, b) => a.id - b.id);
  return nodes;
}

function scanCost(state, low, high) {
  const nodes = [];
  for (const node of state.nodes.values()) {
    if (node.cost >= low && node.cost <= high) {
      nodes.push(node);
    }
  }
  nodes.sort((a, b) => a.id - b.id);
  return nodes;
}

function scanName(state, text) {
  const nodes = [];
  for (const node of state.nodes.values()) {
    if (node.name.includes(text)) {
      nodes.push(node);
    }
  }
  nodes.sort((a, b) => a.id - b.id);
  return nodes;
}

function execute(state, args) {
  if (args.length === 0) {
    return { error: "ARGS", lines: [] };
  }
  const mode = args[0];
  let nodes = [];
  if (mode === "ALL") {
    if (args.length !== 1) {
      return { error: "ARGS", lines: [] };
    }
    nodes = scanAll(state);
  } else if (mode === "LEARNED") {
    if (args.length !== 1) {
      return { error: "ARGS", lines: [] };
    }
    nodes = scanAll(state).filter((node) => node.learned);
  } else if (mode === "READY") {
    if (args.length !== 1) {
      return { error: "ARGS", lines: [] };
    }
    nodes = mutations.readyNodes(state);
    nodes.sort((a, b) => (a.cost - b.cost) || (a.id - b.id));
  } else if (mode === "NAME") {
    if (args.length !== 2) {
      return { error: "ARGS", lines: [] };
    }
    nodes = scanName(state, args[1]);
  } else if (mode === "COST") {
    if (args.length !== 3) {
      return { error: "ARGS", lines: [] };
    }
    const low = parser.parseRange(args[1], 0, 1000000);
    const high = parser.parseRange(args[2], 0, 1000000);
    if (low === null || high === null || low > high) {
      return { error: "ARGS", lines: [] };
    }
    nodes = scanCost(state, low, high);
  } else if (mode === "TOP") {
    if (args.length !== 2) {
      return { error: "ARGS", lines: [] };
    }
    const limit = parser.parseRange(args[1], 0, 1000000000);
    if (limit === null) {
      return { error: "ARGS", lines: [] };
    }
    const ranked = ranking.rankLearned(state, limit);
    const lines = [];
    ranked.forEach((node, index) => {
      lines.push("RANK " + (index + 1) + " " + node.id + " " + node.name +
        " " + node.power + " " + node.cost);
    });
    return { error: null, lines: lines.length > 0 ? lines : ["EMPTY"] };
  } else {
    return { error: "MODE", lines: [] };
  }
  const lines = nodes.map(formatNode);
  return { error: null, lines: lines.length > 0 ? lines : ["EMPTY"] };
}

module.exports = { formatNode, scanAll, scanCost, scanName, execute };
