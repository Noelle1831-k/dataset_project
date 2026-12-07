"use strict";

const { FIX_FINAL, eventStatus } = require("./domain");
const { filterEvents, standings, topTeams } = require("./search");

function meanBp(total, count) {
  if (count === 0) {
    return 0;
  }
  return Math.floor((total * 10000) / count);
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  return values[Math.floor((values.length - 1) / 2)];
}

function eventLine(reg, ev) {
  const roster = reg.eventTeams(ev.eid);
  const crew = reg.eventRefs(ev.eid);
  const fixtures = reg.eventFixtures(ev.eid);
  const finals = fixtures.filter((fx) => fx.status === FIX_FINAL).length;
  const status = eventStatus(roster.length, ev.capacity, finals);
  return `OK REPORT kind=event id=${ev.eid} sport=${ev.sport} capacity=${ev.capacity} ` +
    `fee=${ev.fee} teams=${roster.length} refs=${crew.length} fixtures=${fixtures.length} ` +
    `final=${finals} goals=${reg.eventGoals(ev.eid)} status=${status}`;
}

function statsLine(reg) {
  const totals = [];
  for (const fx of reg.allFixtures()) {
    if (fx.status === FIX_FINAL) {
      totals.push(fx.homeScore + fx.awayScore);
    }
  }
  totals.sort((left, right) => left - right);
  let goals = 0;
  for (const value of totals) {
    goals += value;
  }
  const count = totals.length;
  return `OK REPORT kind=stats events=${reg.eventsCount()} teams=${reg.teamsCount()} ` +
    `refs=${reg.refsCount()} fixtures=${reg.fixturesCount()} final=${count} goals=${goals} ` +
    `mean_bp=${meanBp(goals, count)} median=${lowerMedian(totals)} ` +
    `max=${count ? totals[count - 1] : 0} min=${count ? totals[0] : 0}`;
}

function tableLines(reg, ev) {
  const rows = standings(reg, ev.eid);
  const lines = [`OK REPORT kind=table event=${ev.eid} rows=${rows.length}`];
  rows.forEach((tm, index) => {
    const diff = tm.goalsFor - tm.goalsAgainst;
    lines.push(`ROW pos=${index + 1} team=${tm.tid} seed=${tm.seed} played=${tm.played} ` +
      `w=${tm.wins} d=${tm.draws} l=${tm.losses} gf=${tm.goalsFor} ga=${tm.goalsAgainst} ` +
      `gd=${diff} points=${tm.points}`);
  });
  return lines;
}

function filterLines(reg, sport, status) {
  const selected = filterEvents(reg, sport, status);
  const lines = [`OK REPORT kind=filter n=${selected.length}`];
  for (const item of selected) {
    lines.push(`EV id=${item.event.eid} sport=${item.event.sport} status=${item.status} ` +
      `teams=${reg.eventTeams(item.event.eid).length} ` +
      `fixtures=${reg.eventFixtures(item.event.eid).length}`);
  }
  return lines;
}

function topLines(reg, ev, k) {
  const rows = topTeams(reg, ev.eid, k);
  const lines = [`OK REPORT kind=top event=${ev.eid} n=${rows.length}`];
  rows.forEach((tm, index) => {
    lines.push(`RANK r=${index + 1} team=${tm.tid} goals=${tm.goalsFor} points=${tm.points}`);
  });
  return lines;
}

module.exports = { meanBp, lowerMedian, eventLine, statsLine, tableLines, filterLines, topLines };
