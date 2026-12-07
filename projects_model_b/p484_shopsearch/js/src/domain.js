"use strict";

const { ProtocolError, parseWord, parseInteger } = require("./lexer");

const PRICE_MIN = 1;
const PRICE_MAX = 100000000;
const STOCK_MIN = 0;
const STOCK_MAX = 10000000;
const RATING_MIN = 0;
const RATING_MAX = 50000;
const ID_LIMIT = 16;

function productId(text) {
  return parseWord(text, ID_LIMIT);
}

function buildProduct(args) {
  if (args.length !== 6) {
    throw new ProtocolError("SYNTAX", "REGISTER expects 6 fields");
  }
  return {
    pid: productId(args[0]),
    name: parseWord(args[1], 24),
    category: parseWord(args[2], 24),
    price: parseInteger(args[3], PRICE_MIN, PRICE_MAX),
    stock: parseInteger(args[4], STOCK_MIN, STOCK_MAX),
    rating: parseInteger(args[5], RATING_MIN, RATING_MAX),
  };
}

function numericFields(args) {
  if (args.length !== 3) {
    throw new ProtocolError("SYNTAX", "UPDATE expects id and 3 values");
  }
  return {
    price: parseInteger(args[0], PRICE_MIN, PRICE_MAX),
    stock: parseInteger(args[1], STOCK_MIN, STOCK_MAX),
    rating: parseInteger(args[2], RATING_MIN, RATING_MAX),
  };
}

module.exports = {
  PRICE_MIN, PRICE_MAX, STOCK_MIN, STOCK_MAX, RATING_MIN, RATING_MAX,
  ID_LIMIT, productId, buildProduct, numericFields,
};
