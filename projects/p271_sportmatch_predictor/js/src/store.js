"use strict";

function makeTeam(sport, wins, draws, losses, gf, ga) {
  return {
    sport: sport,
    w: wins,
    d: draws,
    l: losses,
    gf: gf,
    ga: ga
  };
}

function makeFixture(home, away, sport, seq) {
  return {
    home: home,
    away: away,
    sport: sport,
    seq: seq,
    hasPred: false,
    ph: 0,
    pd: 0,
    pa: 0,
    pick: "",
    evaluated: false,
    actual: "",
    skill: 0
  };
}

class Store {
  constructor() {
    this.teams = {};
    this.fixtures = {};
    this.seq = 0;
    this.actionSeq = 0;
  }

  teamExists(tid) {
    return Object.prototype.hasOwnProperty.call(this.teams, tid);
  }

  fixtureExists(fid) {
    return Object.prototype.hasOwnProperty.call(this.fixtures, fid);
  }

  teamIds() {
    return Object.keys(this.teams).sort();
  }

  fixtureIdsSorted() {
    const order = [];
    for (const fid of Object.keys(this.fixtures)) {
      order.push([this.fixtures[fid].seq, fid]);
    }
    order.sort((a, b) => a[0] - b[0]);
    const ids = [];
    for (const pair of order) {
      ids.push(pair[1]);
    }
    return ids;
  }

  fixtureCount() {
    return Object.keys(this.fixtures).length;
  }

  snapshotTeam(tid) {
    const team = this.teams[tid];
    return makeTeam(team.sport, team.w, team.d, team.l, team.gf, team.ga);
  }

  clearPrediction(fid) {
    const fixture = this.fixtures[fid];
    fixture.hasPred = false;
    fixture.ph = 0;
    fixture.pd = 0;
    fixture.pa = 0;
    fixture.pick = "";
  }

  clearEvaluation(fid) {
    const fixture = this.fixtures[fid];
    fixture.evaluated = false;
    fixture.actual = "";
    fixture.skill = 0;
  }
}

module.exports = { makeTeam, makeFixture, Store };
