"use strict";

const domain = require("./domain");
const { ProtocolError } = require("./lexer");

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function evaluateLeaderboard(registry, skill, limit) {
  if (registry.count() === 0) throw new ProtocolError("EMPTY");
  const users = registry.allUsers().slice();
  users.sort((left, right) => {
    const byPoints = right.points[skill] - left.points[skill];
    return byPoints !== 0 ? byPoints : compareIds(left.uid, right.uid);
  });
  const lines = [];
  for (let index = 0; index < Math.min(limit, users.length); index += 1) {
    const user = users[index];
    lines.push("RANK " + (index + 1) + " " + user.uid + " " + user.points[skill]);
  }
  return lines;
}

function compatibility(left, right) {
  let score = 0;
  for (const skill of domain.SKILLS) {
    const a = domain.skillPct(left.points[skill], left.goals[skill]);
    const b = domain.skillPct(right.points[skill], right.goals[skill]);
    score += domain.BASIS - Math.abs(a - b);
  }
  return score;
}

function findMatch(registry, uid) {
  const user = registry.get(uid);
  const peers = registry.allUsers().filter((candidate) => candidate.uid !== uid);
  if (peers.length === 0) throw new ProtocolError("EMPTY");
  let best = peers[0];
  let bestScore = compatibility(user, best);
  for (const peer of peers) {
    const score = compatibility(user, peer);
    if (score > bestScore || (score === bestScore && compareIds(peer.uid, best.uid) < 0)) {
      best = peer;
      bestScore = score;
    }
  }
  return ["MATCH " + best.uid + " score=" + bestScore + " peer_focus=" + best.focus];
}

module.exports = { evaluateLeaderboard, compatibility, findMatch, compareIds };
