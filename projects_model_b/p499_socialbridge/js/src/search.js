"use strict";

const { ROLE_PRO, ROLE_STUDENT, formatProfileRow } = require("./domain");
const { decodeInt, decodeEnum, decodeWord, requireKeys } = require("./lexer");
const { searchSummary } = require("./metrics");
const { compareText } = require("./registry");

function rankedRows(registry, role, field, city, minimumYoe) {
  const matched = [];
  for (const uid of Object.keys(registry.users).sort(compareText)) {
    const profile = registry.users[uid];
    if (!profile.active || profile.role !== role) continue;
    if (field !== undefined && profile.field !== field) continue;
    if (city !== undefined && profile.city !== city) continue;
    if (profile.yoe < minimumYoe) continue;
    const accepted = registry.acceptedFor(uid);
    const declined = registry.declinedFor(uid);
    matched.push({
      id: uid, name: profile.name, role: profile.role, field: profile.field,
      city: profile.city, yoe: profile.yoe, capacity: profile.capacity,
      accepted, declined, score: profileScore(profile, accepted, declined),
    });
  }
  return matched;
}

function profileScore(profile, accepted, declined) {
  const value = 100 * profile.yoe + 10 * profile.capacity + 5 * accepted - 2 * declined;
  return value > 0 ? value : 0;
}

function runSearch(registry, args) {
  requireKeys(args, [], ["role", "field", "city", "minyoe", "top"]);
  const role = decodeEnum(args.role === undefined ? ROLE_PRO : args.role,
    [ROLE_STUDENT, ROLE_PRO]);
  const field = args.field === undefined ? undefined : decodeWord(args.field, 16);
  const city = args.city === undefined ? undefined : decodeWord(args.city, 16);
  const minimumYoe = decodeInt(args.minyoe === undefined ? "0" : args.minyoe, 0, 60);
  const top = decodeInt(args.top === undefined ? "5" : args.top, 1, 20);
  const matched = rankedRows(registry, role, field, city, minimumYoe);
  matched.sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    if (left.yoe !== right.yoe) return right.yoe - left.yoe;
    return compareText(left.id, right.id);
  });
  const visible = matched.slice(0, top);
  const lines = visible.map((row) => "ROW " + formatProfileRow(row, row.accepted, row.declined));
  lines.push(searchSummary(matched.length, visible.length, visible));
  return lines;
}

function validateTop(text) {
  return decodeInt(text, 1, 20);
}

module.exports = { runSearch, rankedRows, validateTop };
