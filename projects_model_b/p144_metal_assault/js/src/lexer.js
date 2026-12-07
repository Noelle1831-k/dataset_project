"use strict";

const ROLES = ["ASSAULT", "RECON", "SUPPORT"];

function splitTokens(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseInteger(token, low, high) {
  if (typeof token !== "string" || !/^[+-]?\d+$/.test(token)) {
    return { value: null, code: "BAD_INT" };
  }
  const value = parseInt(token, 10);
  if (!Number.isInteger(value) || value < low || value > high) {
    return { value: null, code: "RANGE" };
  }
  return { value, code: "" };
}

function validId(token) {
  return typeof token === "string" && /^[A-Za-z0-9_-]{1,16}$/.test(token);
}

function parseOptions(tokens, allowed) {
  const fields = {};
  for (let index = 0; index < tokens.length; index += 1) {
    const token = tokens[index];
    const split = token.indexOf("=");
    if (split < 0) {
      return { fields: null, code: "SYNTAX" };
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!key || !allowed.includes(key) || fields[key] !== undefined || !value) {
      return { fields: null, code: "BAD_FIELD" };
    }
    fields[key] = value;
  }
  return { fields, code: "" };
}

function roleValue(text) {
  const role = String(text).toUpperCase();
  return ROLES.includes(role) ? role : null;
}

module.exports = { ROLES, splitTokens, parseInteger, validId, parseOptions, roleValue };
