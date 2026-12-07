"use strict";

const { decodeInt, decodeWord } = require("./lexer");

const REFERENCE_YEAR = 2026;
const ACTIVITIES = ["beach", "city", "nature", "food", "culture"];
const TRIP_FIELDS = ["id", "dest", "year", "days", "cost", "rating", "activity", "photos"];
const CHANGE_FIELDS = ["dest", "year", "days", "cost", "rating", "activity", "photos"];

function createTrip(values) {
  return {
    id: values.id,
    dest: values.dest,
    year: values.year,
    days: values.days,
    cost: values.cost,
    rating: values.rating,
    activity: values.activity,
    photos: values.photos
  };
}

function copyTrip(trip) {
  return createTrip(trip);
}

function tripStatus(trip) {
  return trip.year < REFERENCE_YEAR ? "past" : "future";
}

function checkValues(values) {
  const ident = decodeWord(values.id, 24);
  if (ident.error) return ident.error;
  const dest = decodeWord(values.dest, 24);
  if (dest.error) return dest.error;
  const year = decodeInt(values.year, 1900, 2100);
  if (year.error) return year.error;
  const days = decodeInt(values.days, 1, 365);
  if (days.error) return days.error;
  const cost = decodeInt(values.cost, 0, 100000000);
  if (cost.error) return cost.error;
  const rating = decodeInt(values.rating, 0, 10000);
  if (rating.error) return rating.error;
  if (!ACTIVITIES.includes(values.activity)) return "BAD_ARG";
  const photos = decodeInt(values.photos === undefined ? "0" : values.photos, 0, 999);
  if (photos.error) return photos.error;
  Object.assign(values, { id: ident.value, dest: dest.value, year: year.value, days: days.value,
    cost: cost.value, rating: rating.value, photos: photos.value });
  return "";
}

function buildTrip(fields) {
  const missing = TRIP_FIELDS.filter((name) => name !== "photos" && !(name in fields));
  if (missing.length) return { trip: null, error: "MISSING_ARG" };
  if (Object.keys(fields).some((name) => !TRIP_FIELDS.includes(name))) {
    return { trip: null, error: "BAD_ARG" };
  }
  const values = Object.assign({}, fields);
  const error = checkValues(values);
  if (error) return { trip: null, error };
  return { trip: createTrip(values), error: "" };
}

function applyChanges(trip, fields) {
  if (!Object.keys(fields).length) return { trip: null, error: "MISSING_ARG" };
  if (Object.keys(fields).some((name) => !CHANGE_FIELDS.includes(name))) {
    return { trip: null, error: "BAD_ARG" };
  }
  const values = {
    id: trip.id, dest: trip.dest, year: String(trip.year), days: String(trip.days),
    cost: String(trip.cost), rating: String(trip.rating), activity: trip.activity,
    photos: String(trip.photos)
  };
  Object.assign(values, fields);
  const error = checkValues(values);
  if (error) return { trip: null, error };
  return { trip: createTrip(values), error: "" };
}

module.exports = { REFERENCE_YEAR, ACTIVITIES, TRIP_FIELDS, CHANGE_FIELDS,
  createTrip, copyTrip, tripStatus, buildTrip, applyChanges };
