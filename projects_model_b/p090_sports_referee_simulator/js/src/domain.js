// Domain entities, severity modes and match invariants.
const MODES = ["LENIENT", "STANDARD", "STRICT"];
const MODE_WEIGHT = { LENIENT: 1, STANDARD: 2, STRICT: 3 };
const FLAG_KINDS = { FOUL: 60, OFFSIDE: 40, CARD: 225, TIME: 30, GOAL: 0 };
const DISC_MIN = 0;
const DISC_MAX = 10000;
const CARDS_THRESHOLD = 3;
const ALERT_THRESHOLD = 5000;
const CARD_ESCALATION = 900;

function createTeam(ident) {
  return { ident, goals: 0, discipline: 0, cards: 0, fouls: 0, offsides: 0, times: 0 };
}

function clampDiscipline(team) {
  if (team.discipline < DISC_MIN) {
    team.discipline = DISC_MIN;
  }
  if (team.discipline > DISC_MAX) {
    team.discipline = DISC_MAX;
  }
}

function createMatch(home, away, mode) {
  if (home === away || !MODES.includes(mode)) {
    return null;
  }
  const teams = {};
  teams[home] = createTeam(home);
  teams[away] = createTeam(away);
  return {
    home, away, mode, tick: 0, alerts: 0, flags: 0,
    fouls: 0, cards: 0, goals: 0, teams,
  };
}

function matchIds(match) {
  return [match.home, match.away];
}

function snapshotMatch(match) {
  const teams = {};
  for (const ident of matchIds(match)) {
    const team = match.teams[ident];
    teams[ident] = [team.goals, team.discipline, team.cards, team.fouls, team.offsides, team.times];
  }
  return {
    tick: match.tick, alerts: match.alerts, flags: match.flags,
    fouls: match.fouls, cards: match.cards, goals: match.goals, teams,
  };
}

function restoreMatch(match, snap) {
  match.tick = snap.tick;
  match.alerts = snap.alerts;
  match.flags = snap.flags;
  match.fouls = snap.fouls;
  match.cards = snap.cards;
  match.goals = snap.goals;
  for (const ident of Object.keys(snap.teams)) {
    const team = match.teams[ident];
    if (team === undefined) {
      continue;
    }
    const values = snap.teams[ident];
    team.goals = values[0];
    team.discipline = values[1];
    team.cards = values[2];
    team.fouls = values[3];
    team.offsides = values[4];
    team.times = values[5];
  }
}

function penaltyFor(kind, mode) {
  const base = FLAG_KINDS[kind];
  if (base === undefined) {
    return undefined;
  }
  return base * MODE_WEIGHT[mode];
}

module.exports = {
  MODES, MODE_WEIGHT, FLAG_KINDS, DISC_MAX, CARDS_THRESHOLD, ALERT_THRESHOLD,
  CARD_ESCALATION, createTeam, clampDiscipline, createMatch, matchIds,
  snapshotMatch, restoreMatch, penaltyFor,
};
