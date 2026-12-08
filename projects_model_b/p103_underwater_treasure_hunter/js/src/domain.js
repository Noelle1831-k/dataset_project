// Domain constants, plain entity builders and deterministic finds.
const SITE_ORDER = ["reef", "cave", "wreck"];
const SITE_PROFILES = {
  reef: { depth: 10, oxygen: 8, baseWeight: 2 },
  cave: { depth: 30, oxygen: 15, baseWeight: 4 },
  wreck: { depth: 50, oxygen: 22, baseWeight: 7 },
};
const ARTIFACT_TYPES = ["coin", "pearl", "amphora", "idol", "chart", "gem"];
const STATUS_READY = "ready";
const STATUS_DIVING = "diving";
const STATUS_SURFACED = "surfaced";

function createExpedition(capacity = 60, oxygen = 100, previous = null) {
  return {
    capacity,
    oxygen,
    status: STATUS_READY,
    site: "none",
    depth: 0,
    turn: 0,
    dives: 0,
    cargoCount: 0,
    cargoWeight: 0,
    cargoValue: 0,
    finds: [],
    runs: previous ? previous.runs.slice() : [],
    nextRun: previous ? previous.nextRun : 1,
    initialized: true,
  };
}

function cloneState(state) {
  return JSON.parse(JSON.stringify(state));
}

function validSite(site) {
  return SITE_PROFILES[site] || null;
}

function makeArtifact(state, site) {
  const index = SITE_ORDER.indexOf(site);
  const variant = (state.turn * 7 + state.dives * 11 + index * 13) % 6;
  const profile = SITE_PROFILES[site];
  const weight = profile.baseWeight + (variant % 3);
  const value = profile.depth * 2 + variant * 13 + state.turn * 7 + index * 5;
  const hazard = (state.turn + state.dives + index) % 5 === 0;
  return {
    id: state.finds.length + 1,
    type: ARTIFACT_TYPES[variant],
    site,
    weight,
    value,
    turn: state.turn,
    collected: false,
    hazard,
  };
}

function profileSummary(site) {
  const profile = SITE_PROFILES[site];
  return { depth: profile.depth, cost: profile.oxygen };
}

module.exports = {
  SITE_ORDER, SITE_PROFILES, ARTIFACT_TYPES, STATUS_READY, STATUS_DIVING,
  STATUS_SURFACED, createExpedition, cloneState, validSite, makeArtifact,
  profileSummary,
};
