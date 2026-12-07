"use strict";

const ROLES = ["assault", "recon", "support", "heavy"];
const ROLE_MULTIPLIER = { assault: 2, recon: 1, support: 1, heavy: 3 };
const TARGETS = {
  grunt: { hp: 8, threatDrop: 5 },
  elite: { hp: 18, threatDrop: 10 },
  boss: { hp: 40, threatDrop: 20 },
};
const STATUSES = ["active", "alert", "critical"];
const SORT_ORDERS = ["score_desc", "score_asc", "id_asc", "call_asc", "threat_desc"];
const MAX_AGENTS = 128;

function statusForThreat(threat) {
  if (threat <= 24) return "active";
  if (threat <= 59) return "alert";
  return "critical";
}

function buildAgent(agentId, call, role, zone, threat, ammo, medkits) {
  return {
    id: agentId,
    call,
    role,
    zone,
    threat,
    ammo,
    medkits,
    status: statusForThreat(threat),
    score: 0,
    kills: 0,
    shots: 0,
    engagements: 0,
  };
}

function applyThreat(agent, drop) {
  agent.threat = Math.max(0, agent.threat - drop);
  agent.status = statusForThreat(agent.threat);
}

function agentLine(agent) {
  return `AGENT id=${agent.id} call=${agent.call} role=${agent.role} zone=${agent.zone} ` +
    `status=${agent.status} threat=${agent.threat} ammo=${agent.ammo} medkits=${agent.medkits} ` +
    `score=${agent.score} kills=${agent.kills} shots=${agent.shots} engagements=${agent.engagements}`;
}

function rankLine(rank, agent) {
  return `RANK rank=${rank} id=${agent.id} call=${agent.call} role=${agent.role} ` +
    `status=${agent.status} score=${agent.score} kills=${agent.kills} shots=${agent.shots}`;
}

module.exports = {
  ROLES,
  ROLE_MULTIPLIER,
  TARGETS,
  STATUSES,
  SORT_ORDERS,
  MAX_AGENTS,
  statusForThreat,
  buildAgent,
  applyThreat,
  agentLine,
  rankLine,
};
