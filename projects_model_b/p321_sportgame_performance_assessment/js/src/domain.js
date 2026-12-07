"use strict";

const SPORTS = ["soccer", "basketball", "hockey", "tennis", "rugby"];
const FIELDS = ["goals", "assists", "minutes", "rating"];
const FILTER_SORTS = ["goals", "assists", "minutes", "rating", "rec"];
const RANK_METRICS = ["goals", "assists", "minutes", "rating", "score"];
const FIELD_LIMITS = { goals: [0, 20], assists: [0, 20], minutes: [0, 120], rating: [0, 100] };

function validToken(text, maxLength = 16) {
  if (typeof text !== "string" || text.length === 0 || text.length > maxLength) return false;
  for (const char of text) {
    const letter = char >= "a" && char <= "z";
    const upper = char >= "A" && char <= "Z";
    const digit = char >= "0" && char <= "9";
    if (!letter && !upper && !digit && char !== "_" && char !== "-") return false;
  }
  return true;
}

function validSport(value) {
  return SPORTS.includes(value);
}

function fieldInRange(field, value) {
  const limits = FIELD_LIMITS[field];
  if (limits === undefined || value === null || value === undefined) return false;
  return value >= limits[0] && value <= limits[1];
}

function makeAthlete(athlete, sport, position) {
  if (!validToken(athlete) || !validToken(position) || !validSport(sport)) return null;
  return { athlete, sport, position };
}

function makeRecord(rec, athlete, match, goals, assists, minutes, rating) {
  if (!validToken(match)) return null;
  const values = [goals, assists, minutes, rating];
  for (let i = 0; i < FIELDS.length; i += 1) {
    if (!fieldInRange(FIELDS[i], values[i])) return null;
  }
  return { rec, athlete, match, goals, assists, minutes, rating };
}

function impact(record) {
  return record.goals * 100 + record.assists * 60 + record.minutes + record.rating * 10;
}

function recordMetric(record, metric) {
  const values = {
    goals: record.goals, assists: record.assists, minutes: record.minutes,
    rating: record.rating, rec: record.rec, score: impact(record)
  };
  return values[metric];
}

module.exports = {
  SPORTS, FIELDS, FILTER_SORTS, RANK_METRICS, FIELD_LIMITS,
  validToken, validSport, fieldInRange, makeAthlete, makeRecord, impact, recordMetric
};
