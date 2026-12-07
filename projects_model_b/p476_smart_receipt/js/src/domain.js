"use strict";

const {
  CATEGORIES, checkFields, parseCategory, parseIntStrict, validDate,
  validateId, validateMerchant, InputError,
} = require("./lexer");

const REQUIRED_FIELDS = ["id", "merchant", "category", "amount", "date"];
const UPDATE_FIELDS = ["merchant", "category", "amount", "date"];
const ALLOWED_FIELDS = REQUIRED_FIELDS.slice();

function categoryRank(category) {
  return CATEGORIES.indexOf(category);
}

function makeReceipt(fields) {
  checkFields(fields, REQUIRED_FIELDS, ALLOWED_FIELDS);
  const identifier = validateId(fields.id);
  const merchant = validateMerchant(fields.merchant);
  const category = parseCategory(fields.category);
  const amount = parseIntStrict(fields.amount, 0, 100000000);
  const date = parseIntStrict(fields.date, 20000101, 21001231);
  if (!validDate(date)) {
    throw new InputError("BAD_ARG");
  }
  return Object.freeze({ id: identifier, merchant, category, amount, date });
}

function applyUpdate(base, fields) {
  if (fields.id === undefined) {
    throw new InputError("BAD_ARG");
  }
  checkFields(fields, ["id"], ["id"].concat(UPDATE_FIELDS));
  if (fields.id !== base.id) {
    throw new InputError("BAD_ARG");
  }
  if (!UPDATE_FIELDS.some((key) => fields[key] !== undefined)) {
    throw new InputError("BAD_ARG");
  }
  const values = {
    merchant: base.merchant, category: base.category,
    amount: base.amount, date: base.date,
  };
  if (fields.merchant !== undefined) {
    values.merchant = validateMerchant(fields.merchant);
  }
  if (fields.category !== undefined) {
    values.category = parseCategory(fields.category);
  }
  if (fields.amount !== undefined) {
    values.amount = parseIntStrict(fields.amount, 0, 100000000);
  }
  if (fields.date !== undefined) {
    values.date = parseIntStrict(fields.date, 20000101, 21001231);
    if (!validDate(values.date)) {
      throw new InputError("BAD_ARG");
    }
  }
  return Object.freeze({
    id: base.id, merchant: values.merchant, category: values.category,
    amount: values.amount, date: values.date,
  });
}

function formatMoney(cents) {
  const dollars = Math.floor(cents / 100);
  const remainder = cents % 100;
  return String(dollars) + "." + String(remainder).padStart(2, "0");
}

function receiptLine(receipt) {
  return "REC id=" + receipt.id + " merchant=" + receipt.merchant +
    " category=" + receipt.category + " amount=" + formatMoney(receipt.amount) +
    " date=" + receipt.date;
}

module.exports = {
  REQUIRED_FIELDS, UPDATE_FIELDS, categoryRank,
  makeReceipt, applyUpdate, formatMoney, receiptLine,
};
