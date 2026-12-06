const CATEGORIES = ["MALWARE", "PHISH", "FIREWALL", "INTRUSION"];
const CATEGORY_WEIGHTS = { MALWARE: 5, PHISH: 4, FIREWALL: 3, INTRUSION: 2 };
const SOURCE_PATTERN = /^[A-Za-z0-9._-]{1,32}$/;

function parseInteger(text) {
  if (!text) {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start === text.length) {
    return null;
  }
  for (let index = start; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  return Number(text);
}

function parseCategory(text, allowAll) {
  const upper = text.toUpperCase();
  if (allowAll && upper === "ALL") {
    return upper;
  }
  if (Object.prototype.hasOwnProperty.call(CATEGORY_WEIGHTS, upper)) {
    return upper;
  }
  return null;
}

function parseRecord(args) {
  if (args.length !== 4) {
    return { record: null, error: "ARGS" };
  }
  const recordId = parseInteger(args[0]);
  const severity = parseInteger(args[1]);
  if (recordId === null || severity === null) {
    return { record: null, error: "TYPE" };
  }
  if (recordId < 1 || recordId > 1000000 || severity < 1 || severity > 100) {
    return { record: null, error: "RANGE" };
  }
  const category = parseCategory(args[2], false);
  if (category === null) {
    return { record: null, error: "CAT" };
  }
  if (!SOURCE_PATTERN.test(args[3])) {
    return { record: null, error: "SRC" };
  }
  return { record: { id: recordId, severity, category, source: args[3] }, error: null };
}

function parseId(args) {
  if (args.length !== 1) {
    return { value: null, error: "ARGS" };
  }
  const value = parseInteger(args[0]);
  if (value === null) {
    return { value: null, error: "TYPE" };
  }
  if (value < 1 || value > 1000000) {
    return { value: null, error: "RANGE" };
  }
  return { value, error: null };
}

function parseList(args) {
  if (args.length !== 3) {
    return { options: null, error: "ARGS" };
  }
  const category = parseCategory(args[0], true);
  if (category === null) {
    return { options: null, error: "CAT" };
  }
  const low = parseInteger(args[1]);
  const high = parseInteger(args[2]);
  if (low === null || high === null) {
    return { options: null, error: "TYPE" };
  }
  if (low < 0 || high > 100 || low > high) {
    return { options: null, error: "RANGE" };
  }
  return { options: { category, low, high }, error: null };
}

function parseLimit(args, maximum) {
  if (args.length !== 1) {
    return { value: null, error: "ARGS" };
  }
  const value = parseInteger(args[0]);
  if (value === null) {
    return { value: null, error: "TYPE" };
  }
  if (value < 1 || value > maximum) {
    return { value: null, error: "RANGE" };
  }
  return { value, error: null };
}

function parseCapacity(args) {
  if (args.length !== 1) {
    return { value: null, error: "ARGS" };
  }
  const value = parseInteger(args[0]);
  if (value === null) {
    return { value: null, error: "TYPE" };
  }
  if (value < 0 || value > 500) {
    return { value: null, error: "RANGE" };
  }
  return { value, error: null };
}

module.exports = {
  CATEGORIES,
  CATEGORY_WEIGHTS,
  parseInteger,
  parseRecord,
  parseId,
  parseList,
  parseLimit,
  parseCapacity,
};
