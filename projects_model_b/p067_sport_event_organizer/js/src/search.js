"use strict";

const { eventStatus } = require("./domain");

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function standings(reg, eid) {
  const roster = reg.eventTeams(eid);
  roster.sort((left, right) => {
    if (left.points !== right.points) {
      return right.points - left.points;
    }
    const leftDiff = left.goalsFor - left.goalsAgainst;
    const rightDiff = right.goalsFor - right.goalsAgainst;
    if (leftDiff !== rightDiff) {
      return rightDiff - leftDiff;
    }
    if (left.goalsFor !== right.goalsFor) {
      return right.goalsFor - left.goalsFor;
    }
    if (left.seed !== right.seed) {
      return left.seed - right.seed;
    }
    return compareText(left.tid, right.tid);
  });
  return roster;
}

function topTeams(reg, eid, k) {
  const roster = reg.eventTeams(eid);
  roster.sort((left, right) => {
    if (left.goalsFor !== right.goalsFor) {
      return right.goalsFor - left.goalsFor;
    }
    if (left.points !== right.points) {
      return right.points - left.points;
    }
    if (left.seed !== right.seed) {
      return left.seed - right.seed;
    }
    return compareText(left.tid, right.tid);
  });
  return roster.slice(0, k);
}

function filterEvents(reg, sport, status) {
  const selected = [];
  for (const ev of reg.allEvents()) {
    const state = eventStatus(reg.eventTeams(ev.eid).length, ev.capacity, reg.finalCount(ev.eid));
    if (sport !== null && ev.sport !== sport) {
      continue;
    }
    if (status !== null && state !== status) {
      continue;
    }
    selected.push({ event: ev, status: state });
  }
  selected.sort((left, right) => compareText(left.event.eid, right.event.eid));
  return selected;
}

module.exports = { compareText, standings, topTeams, filterEvents };
