"use strict";

const CATEGORIES = ["caterer", "decorator", "entertainment", "photographer"];
const EVENT_TYPES = ["conference", "party", "wedding"];
const SORT_MODES = ["fee", "rating", "id"];
const VENUES_MAX = 20;
const JOURNAL_LIMIT = 64;
const MONTH_LENGTHS = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31];

function daysInMonth(year, month) {
  if (month === 2 && (year % 400 === 0 || (year % 4 === 0 && year % 100 !== 0))) {
    return 29;
  }
  return MONTH_LENGTHS[month - 1];
}

function decodeDate(text) {
  if (typeof text !== "string" || !/^[0-9]{8}$/.test(text)) {
    return { value: 0, error: "ERR TYPE" };
  }
  const year = Number(text.slice(0, 4));
  const month = Number(text.slice(4, 6));
  const day = Number(text.slice(6, 8));
  if (year < 2000 || year > 2099 || month < 1 || month > 12) {
    return { value: 0, error: "ERR RANGE" };
  }
  if (day < 1 || day > daysInMonth(year, month)) {
    return { value: 0, error: "ERR RANGE" };
  }
  return { value: Number(text), error: null };
}

function orderedPrefs(prefs) {
  return CATEGORIES.filter((category) => prefs.includes(category));
}

function buildEvent(values, lexer) {
  const keyError = lexer.checkKeys(
    values,
    ["TYPE", "GUESTS", "BUDGET", "DATE", "VENUE"],
    ["PREFS"]
  );
  if (keyError !== null) {
    return { event: null, error: keyError };
  }
  const type = lexer.decodeEnum(values.get("TYPE"), EVENT_TYPES);
  if (type.error !== null) {
    return { event: null, error: type.error };
  }
  const guests = lexer.decodeInt(values.get("GUESTS"), 1, 10000);
  if (guests.error !== null) {
    return { event: null, error: guests.error };
  }
  const budget = lexer.decodeInt(values.get("BUDGET"), 1, 100000000);
  if (budget.error !== null) {
    return { event: null, error: budget.error };
  }
  const date = decodeDate(values.get("DATE"));
  if (date.error !== null) {
    return { event: null, error: date.error };
  }
  const venue = values.get("VENUE");
  if (venue.length > VENUES_MAX) {
    return { event: null, error: "ERR ARG" };
  }
  let prefs = [];
  if (values.has("PREFS")) {
    const decoded = lexer.decodeCats(values.get("PREFS"), CATEGORIES);
    if (decoded.error !== null) {
      return { event: null, error: decoded.error };
    }
    prefs = orderedPrefs(decoded.value);
  }
  return {
    event: { eid: "", etype: type.value, guests: guests.value, budget: budget.value,
      date: date.value, venue, prefs },
    error: null,
  };
}

function buildVendor(values, lexer) {
  const keyError = lexer.checkKeys(values, ["CAT", "FEE", "CAP", "RATING"]);
  if (keyError !== null) {
    return { vendor: null, error: keyError };
  }
  const category = lexer.decodeEnum(values.get("CAT"), CATEGORIES);
  if (category.error !== null) {
    return { vendor: null, error: category.error };
  }
  const fee = lexer.decodeInt(values.get("FEE"), 0, 100000000);
  if (fee.error !== null) {
    return { vendor: null, error: fee.error };
  }
  const capacity = lexer.decodeInt(values.get("CAP"), 0, 10000);
  if (capacity.error !== null) {
    return { vendor: null, error: capacity.error };
  }
  const rating = lexer.decodeInt(values.get("RATING"), 0, 100);
  if (rating.error !== null) {
    return { vendor: null, error: rating.error };
  }
  return {
    vendor: { vid: "", category: category.value, fee: fee.value,
      capacity: capacity.value, rating: rating.value },
    error: null,
  };
}

function scoreVendor(event, vendor) {
  const allowance = Math.floor(event.budget / CATEGORIES.length);
  const budgetFit = vendor.fee <= allowance
    ? 100
    : Math.floor((allowance * 100) / Math.max(vendor.fee, 1));
  const capFit = vendor.capacity >= event.guests
    ? 100
    : Math.floor((vendor.capacity * 100) / event.guests);
  return Math.floor((budgetFit * 30 + capFit * 30 + vendor.rating * 40) / 100);
}

module.exports = {
  CATEGORIES,
  EVENT_TYPES,
  SORT_MODES,
  VENUES_MAX,
  JOURNAL_LIMIT,
  daysInMonth,
  decodeDate,
  orderedPrefs,
  buildEvent,
  buildVendor,
  scoreVendor,
};
