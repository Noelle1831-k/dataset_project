const TODAY = 20260101;
const DOC_TYPES = ["INVOICE", "RECEIPT", "PAYMENT", "TAX"];
const MAX_AMOUNT = 1000000000;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  let sign = 1;
  let start = 0;
  if (token[0] === "-") {
    sign = -1;
    start = 1;
  }
  if (start >= token.length || token.length - start > 10) {
    return null;
  }
  let value = 0;
  for (let index = start; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
  }
  value *= sign;
  if (value < -2147483648 || value > 2147483647) {
    return null;
  }
  return value;
}

function validId(token) {
  return typeof token === "string" && /^[A-Za-z0-9_]{1,12}$/.test(token);
}

function validTag(token) {
  return typeof token === "string" && /^[A-Za-z0-9_]{1,16}$/.test(token);
}

function isLeap(year) {
  return (year % 4 === 0 && year % 100 !== 0) || year % 400 === 0;
}

function validDate(token) {
  if (typeof token !== "string" || token.length !== 8) {
    return false;
  }
  const value = parseInteger(token);
  if (value === null || value < 20000101 || value > 21001231) {
    return false;
  }
  const year = Math.floor(value / 10000);
  const month = Math.floor(value / 100) % 100;
  const day = value % 100;
  if (month < 1 || month > 12) {
    return false;
  }
  const days = [31, isLeap(year) ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31];
  return day >= 1 && day <= days[month - 1];
}

function parseType(token) {
  for (let index = 0; index < DOC_TYPES.length; index += 1) {
    if (token === DOC_TYPES[index]) {
      return DOC_TYPES[index];
    }
  }
  return null;
}

function parseTypeOrAll(token) {
  if (token === "ALL") {
    return "ALL";
  }
  return parseType(token);
}

function validAmount(token) {
  const value = parseInteger(token);
  if (value === null || value < 0 || value > MAX_AMOUNT) {
    return null;
  }
  return value;
}

function validK(token) {
  const value = parseInteger(token);
  if (value === null || value < 1 || value > 1000) {
    return null;
  }
  return value;
}

module.exports = {
  TODAY,
  DOC_TYPES,
  tokenize,
  parseInteger,
  validId,
  validTag,
  validDate,
  parseType,
  parseTypeOrAll,
  validAmount,
  validK,
};
