const MAX_ID = 999999;
const MAX_AMOUNT = 1000000000;
const MAX_CATEGORY = 16;

function allDigits(text) {
  if (text.length === 0) {
    return false;
  }
  for (const ch of text) {
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function isLeap(year) {
  if (year % 400 === 0) {
    return true;
  }
  if (year % 100 === 0) {
    return false;
  }
  return year % 4 === 0;
}

function daysInMonth(year, month) {
  const values = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31];
  if (month === 2 && isLeap(year)) {
    return 29;
  }
  return values[month - 1];
}

function fail(code) {
  throw new Error(code);
}

function parseId(text) {
  if (!allDigits(text)) {
    fail("BAD_ID");
  }
  const value = Number(text);
  if (value < 1 || value > MAX_ID) {
    fail("BAD_ID");
  }
  return value;
}

function parseType(text) {
  if (text === "I" || text === "E") {
    return text;
  }
  fail("BAD_TYPE");
}

function parseAmount(text) {
  if (!allDigits(text)) {
    fail("BAD_AMOUNT");
  }
  const value = Number(text);
  if (value < 1 || value > MAX_AMOUNT) {
    fail("BAD_AMOUNT");
  }
  return value;
}

function parseCategory(text) {
  if (text.length === 0 || text.length > MAX_CATEGORY) {
    fail("BAD_CATEGORY");
  }
  const first = text[0];
  if (first < "a" || first > "z") {
    fail("BAD_CATEGORY");
  }
  for (let index = 1; index < text.length; index += 1) {
    const ch = text[index];
    const good = (ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9") || ch === "_";
    if (!good) {
      fail("BAD_CATEGORY");
    }
  }
  return text;
}

function parseDate(text) {
  if (text.length !== 8 || !allDigits(text)) {
    fail("BAD_DATE");
  }
  const year = Number(text.slice(0, 4));
  const month = Number(text.slice(4, 6));
  const day = Number(text.slice(6, 8));
  if (year < 2000 || year > 2099) {
    fail("BAD_DATE");
  }
  if (month < 1 || month > 12) {
    fail("BAD_DATE");
  }
  if (day < 1 || day > daysInMonth(year, month)) {
    fail("BAD_DATE");
  }
  return year * 10000 + month * 100 + day;
}

function parseFilterType(text) {
  if (text === "ALL") {
    return "A";
  }
  if (text === "I" || text === "E") {
    return text;
  }
  fail("BAD_FILTER");
}

function parseFilterCategory(text) {
  if (text === "ALL") {
    return null;
  }
  return parseCategory(text);
}

function parsePositive(text, code) {
  if (!allDigits(text)) {
    fail(code);
  }
  const value = Number(text);
  if (value < 1) {
    fail(code);
  }
  return value;
}

module.exports = {
  allDigits,
  isLeap,
  daysInMonth,
  parseId,
  parseType,
  parseAmount,
  parseCategory,
  parseDate,
  parseFilterType,
  parseFilterCategory,
  parsePositive,
};
