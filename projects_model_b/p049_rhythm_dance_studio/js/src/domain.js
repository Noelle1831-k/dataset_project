'use strict';
// Domain entity factory, derived score/status and mutable field bounds.
const { STYLES, FIELDS } = require("./lexer");

const LIMITS = { LEVEL: [1, 5], FEE: [0, 1000000], ENROLLED: [0, 10000], RATING: [0, 10000] };
const HOT_ENROLLED = 20;
const HOT_RATING = 8000;
const STEADY_RATING = 6000;

function createClass(cid, style, level, fee) {
  return {
    cid: cid,
    style: style,
    level: level,
    fee: fee,
    enrolled: 0,
    rating: 0,
    score() {
      return Math.floor((this.enrolled * 100 + this.rating) * this.level / 100);
    },
    status() {
      if (this.enrolled >= HOT_ENROLLED && this.rating >= HOT_RATING) {
        return "HOT";
      }
      if (this.rating >= STEADY_RATING) {
        return "STEADY";
      }
      return "COLD";
    },
    clone() {
      const copy = createClass(this.cid, this.style, this.level, this.fee);
      copy.enrolled = this.enrolled;
      copy.rating = this.rating;
      return copy;
    }
  };
}

function styleOk(style) { return STYLES.indexOf(style) >= 0; }
function fieldOk(field) { return FIELDS.indexOf(field) >= 0; }
function boundsFor(field) { return LIMITS[field]; }

module.exports = { createClass, styleOk, fieldOk, boundsFor, LIMITS };
