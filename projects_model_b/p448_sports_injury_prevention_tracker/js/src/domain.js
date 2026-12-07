"use strict";

const SPORTS = new Set(["running", "soccer", "basketball", "swimming", "cycling", "tennis"]);
const OPEN = "open";
const REHAB = "rehab";
const CLEARED = "cleared";

function createAthlete(athleteId, sport, readiness, name = "") {
  return { athleteId, sport, readiness, name };
}

function createEpisode(episodeId, athleteId, injury, severity, days, progress = 0) {
  return { episodeId, athleteId, injury, severity, days, progress };
}

function isToken(value) {
  return typeof value === "string" && /^[A-Za-z0-9_]{1,16}$/.test(value);
}

function statusFor(progress) {
  if (progress <= 0) {
    return OPEN;
  }
  if (progress >= 100) {
    return CLEARED;
  }
  return REHAB;
}

function episodePenalty(episode) {
  let penalty = episode.severity * 4 + Math.floor(episode.days / 30);
  if (episode.progress < 50) {
    penalty += 2;
  }
  return penalty;
}

function preventionScore(athlete, episodes) {
  let penalties = 0;
  for (const episode of episodes) {
    if (episode.athleteId === athlete.athleteId && statusFor(episode.progress) !== CLEARED) {
      penalties += episodePenalty(episode);
    }
  }
  return Math.max(0, Math.min(100, athlete.readiness - penalties));
}

function adviceFor(score, activeCount) {
  if (score < 50 || activeCount >= 2) {
    return "CLINICAL";
  }
  if (score < 70) {
    return "MOBILITY";
  }
  return "DYNAMIC";
}

module.exports = { SPORTS, OPEN, REHAB, CLEARED, createAthlete, createEpisode,
  isToken, statusFor, episodePenalty, preventionScore, adviceFor };
