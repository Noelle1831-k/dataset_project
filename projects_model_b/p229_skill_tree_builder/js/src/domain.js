"use strict";

const STATUS_MAXED = "maxed";
const STATUS_LEARNED = "learned";
const STATUS_LOCKED = "locked";
const STATUS_AVAILABLE = "available";

function makeNode(skillId, tier, cost, maxRank, prereq) {
  return { skillId, tier, cost, maxRank, prereq, ranks: 0 };
}

function scoreOf(node) {
  return node.ranks * node.tier * 100 + node.cost * 10 + node.maxRank;
}

function statusOf(node, prereq) {
  if (node.ranks >= node.maxRank) return STATUS_MAXED;
  if (node.ranks > 0) return STATUS_LEARNED;
  if (node.prereq !== null && (prereq === null || prereq.ranks < prereq.maxRank)) {
    return STATUS_LOCKED;
  }
  return STATUS_AVAILABLE;
}

function needRanks(node, prereq) {
  if (node.prereq === null || prereq === null) return 0;
  const missing = prereq.maxRank - prereq.ranks;
  return missing > 0 ? missing : 0;
}

function prerequisiteReady(node, prereq) {
  if (node.prereq === null) return true;
  return prereq !== null && prereq.ranks >= prereq.maxRank;
}

module.exports = { makeNode, scoreOf, statusOf, needRanks, prerequisiteReady };
