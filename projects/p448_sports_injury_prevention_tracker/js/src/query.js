"use strict";

// Filter predicates plus STATUS and LIST query rendering.
const parser = require("./parser");
const analytics = require("./analytics");

function levelAtLeast(athlete, minimum) {
  if (minimum <= 0) {
    return true;
  }
  return athlete.level >= minimum;
}

function selectAthletes(state, sport, minLevel) {
  const chosen = [];
  for (const athlete of state.athletesOf(sport)) {
    if (!levelAtLeast(athlete, minLevel)) {
      continue;
    }
    chosen.push(athlete.aid);
  }
  return chosen;
}

function statusLine(state, tokens) {
  if (!parser.arity(tokens, 2)) {
    return "ERR ARG";
  }
  const aid = tokens[1];
  if (!parser.isName(aid)) {
    return "ERR ARG";
  }
  const athlete = state.getAthlete(aid);
  if (athlete === undefined) {
    return "ERR NOENT";
  }
  const injuries = state.injuriesOf(aid);
  const summary = analytics.summarize(injuries);
  const score = analytics.scoreOf(athlete, injuries);
  return "STATUS " + athlete.aid + " " + athlete.name + " " + athlete.sport + " " +
    athlete.age + " " + athlete.level + " " + summary.count + " " + summary.avgSev + " " +
    summary.days + " " + summary.avgRec + " " + score;
}

function listAthletes(state, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return "ERR ARG";
  }
  const sport = tokens[1];
  if (!parser.isName(sport)) {
    return "ERR ARG";
  }
  let minLevel = 0;
  if (tokens.length === 3) {
    minLevel = parser.parseInteger(tokens[2], 1, 5);
    if (minLevel === null) {
      return "ERR ARG";
    }
  }
  const ids = selectAthletes(state, sport, minLevel);
  return "LIST " + sport + " " + ids.length + " " + parser.joinIds(ids);
}

module.exports = { levelAtLeast, selectAthletes, statusLine, listAthletes };
