"use strict";

const analytics = require("./analytics");
const parser = require("./parser");
const { Item } = require("./store");

class Mutator {
  constructor(store, history) {
    this.store = store;
    this.history = history;
  }

  add(args) {
    if (args.length !== 7) {
      return "ERR SYNTAX";
    }
    const ident = args[0];
    const name = args[1];
    if (!parser.validIdent(ident) || !parser.validToken(name, parser.MAX_NAME_LEN)) {
      return "ERR BAD_ARG";
    }
    const numbers = args.slice(2).map((token) => parser.parseInteger(token));
    if (numbers.some((value) => value === null)) {
      return "ERR BAD_ARG";
    }
    const loc = numbers[0];
    const cx = numbers[1];
    const dup = numbers[2];
    const cov = numbers[3];
    const style = numbers[4];
    if (loc < 1 || loc > 100000) {
      return "ERR BAD_ARG";
    }
    if (cx < 1 || cx > 1000) {
      return "ERR BAD_ARG";
    }
    if (dup < 0 || dup > 10000 || cov < 0 || cov > 10000) {
      return "ERR BAD_ARG";
    }
    if (style < 0 || style > 1000) {
      return "ERR BAD_ARG";
    }
    if (this.store.has(ident)) {
      return "ERR ID_EXISTS";
    }
    if (this.store.isFull()) {
      return "ERR CAPACITY";
    }
    const item = new Item(ident, name, loc, cx, dup, cov, style);
    this.store.insert(item);
    this.history.recordAdd(ident);
    return "OK ADD " + ident + " score=" + analytics.calcScore(item);
  }

  update(args) {
    if (args.length !== 3) {
      return "ERR SYNTAX";
    }
    const ident = args[0];
    if (!parser.validIdent(ident)) {
      return "ERR BAD_ARG";
    }
    const field = parser.normalizeField(args[1]);
    if (field === null) {
      return "ERR BAD_ARG";
    }
    const value = parser.fieldValue(field, args[2]);
    if (value === null) {
      return "ERR BAD_ARG";
    }
    const item = this.store.get(ident);
    if (item === null) {
      return "ERR NO_ENTITY";
    }
    const oldValue = item.valueOf(field);
    item.setField(field, value);
    this.history.recordUpdate(ident, field, oldValue);
    return "OK UPDATE " + ident + " " + field + "=" + value + " score=" + analytics.calcScore(item);
  }

  delete(args) {
    if (args.length !== 1) {
      return "ERR SYNTAX";
    }
    const ident = args[0];
    if (!parser.validIdent(ident)) {
      return "ERR BAD_ARG";
    }
    const item = this.store.erase(ident);
    if (item === null) {
      return "ERR NO_ENTITY";
    }
    this.history.recordDelete(item);
    return "OK DEL " + ident;
  }

  undo(args) {
    if (args.length !== 0) {
      return "ERR SYNTAX";
    }
    const played = this.history.undo(this.store);
    if (played === null) {
      return "ERR NO_UNDO";
    }
    return "OK UNDO " + played[0] + " " + played[1];
  }
}

module.exports = { Mutator };
