"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

function bestPartner(registry, subject) {
  let bestKey;
  let bestPartner;
  let bestAvail = 0;
  let bestSkill = 0;
  for (const athlete of registry.all()) {
    if (!domain.canMatch(subject, athlete)) {
      continue;
    }
    const availGap = Math.abs(subject.avail - athlete.avail);
    const skillGap = Math.abs(subject.skill - athlete.skill);
    const key = [availGap, skillGap, athlete.id];
    if (bestKey === undefined || compareKeys(key, bestKey) < 0) {
      bestKey = key;
      bestPartner = athlete;
      bestAvail = availGap;
      bestSkill = skillGap;
    }
  }
  return { partner: bestPartner, availGap: bestAvail, skillGap: bestSkill };
}

function compareKeys(left, right) {
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] !== right[index]) {
      return left[index] - right[index];
    }
  }
  return 0;
}

function parseFilter(args) {
  const options = { sport: undefined, skillMin: 1, availMin: 1,
    availMax: 40, sort: "id", limit: 50 };
  const seen = {};
  for (const token of args) {
    const pieces = token.split("=");
    if (pieces.length !== 2 || pieces[1].length === 0) {
      return { error: "ARG" };
    }
    const [key, raw] = pieces;
    const accepted = ["sport", "skill_min", "avail_min", "avail_max", "sort", "limit"];
    if (!accepted.includes(key) || seen[key] === true) {
      return { error: "ARG" };
    }
    seen[key] = true;
    if (key === "sport") {
      if (!lexer.isSport(raw)) {
        return { error: "ARG" };
      }
      options.sport = raw;
    } else if (key === "sort") {
      if (!lexer.SORTS.includes(raw)) {
        return { error: "ARG" };
      }
      options.sort = raw;
    } else if (key === "limit") {
      const value = lexer.parseLimit(raw);
      if (value === undefined) {
        return { error: "ARG" };
      }
      options.limit = value;
    } else {
      const value = lexer.parseInteger(raw, 1, 40);
      if (value === undefined) {
        return { error: "ARG" };
      }
      if (key === "skill_min") {
        options.skillMin = value;
      } else if (key === "avail_min") {
        options.availMin = value;
      } else {
        options.availMax = value;
      }
    }
  }
  if (options.availMin > options.availMax) {
    return { error: "ARG" };
  }
  return { options, error: undefined };
}

function filterRows(registry, args) {
  const parsed = parseFilter(args);
  if (parsed.error !== undefined) {
    return { rows: [], error: parsed.error };
  }
  const options = parsed.options;
  const rows = registry.all().filter((athlete) => {
    if (options.sport !== undefined && athlete.sport !== options.sport) {
      return false;
    }
    if (athlete.skill < options.skillMin) {
      return false;
    }
    return athlete.avail >= options.availMin && athlete.avail <= options.availMax;
  });
  if (options.sort === "skill") {
    rows.sort((a, b) => b.skill - a.skill || b.avail - a.avail || a.id - b.id);
  } else if (options.sort === "avail") {
    rows.sort((a, b) => b.avail - a.avail || b.skill - a.skill || a.id - b.id);
  } else {
    rows.sort((a, b) => a.id - b.id);
  }
  return { rows: rows.slice(0, options.limit), error: undefined };
}

module.exports = { bestPartner, parseFilter, filterRows };
