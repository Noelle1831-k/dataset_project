"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");

function entityArgs(args, required, optional = []) {
  if (args.length === 0) {
    return { eid: null, values: null, error: "ERR ARG" };
  }
  const eid = lexer.decodeId(args[0]);
  if (eid.error !== null) {
    return { eid: null, values: null, error: eid.error };
  }
  const parsed = lexer.parseKeyValues(args.slice(1));
  if (parsed.error !== null) {
    return { eid: null, values: null, error: parsed.error };
  }
  const keyError = lexer.checkKeys(parsed.values, required, optional);
  if (keyError !== null) {
    return { eid: null, values: null, error: keyError };
  }
  return { eid: eid.value, values: parsed.values, error: null };
}

function createEngine(registry, journal) {
  function register(args) {
    const parsed = entityArgs(
      args,
      ["TYPE", "GUESTS", "BUDGET", "DATE", "VENUE"],
      ["PREFS"]
    );
    if (parsed.error !== null) {
      return { lines: [], error: parsed.error };
    }
    const built = domain.buildEvent(parsed.values, lexer);
    if (built.error !== null) {
      return { lines: [], error: built.error };
    }
    const event = { ...built.event, eid: parsed.eid };
    if (registry.getEvent(parsed.eid) !== undefined) {
      return { lines: [], error: "ERR DUP" };
    }
    journal.record(registry.snapshot());
    const addError = registry.addEvent(event);
    if (addError !== null) {
      return { lines: [], error: addError };
    }
    return { lines: ["OK REGISTER " + parsed.eid], error: null };
  }

  function vendor(args) {
    const parsed = entityArgs(args, ["CAT", "FEE", "CAP", "RATING"]);
    if (parsed.error !== null) {
      return { lines: [], error: parsed.error };
    }
    const built = domain.buildVendor(parsed.values, lexer);
    if (built.error !== null) {
      return { lines: [], error: built.error };
    }
    const offer = { ...built.vendor, vid: parsed.eid };
    if (registry.getVendor(parsed.eid) !== undefined) {
      return { lines: [], error: "ERR DUP" };
    }
    journal.record(registry.snapshot());
    const addError = registry.addVendor(offer);
    if (addError !== null) {
      return { lines: [], error: addError };
    }
    return { lines: ["OK VENDOR " + parsed.eid], error: null };
  }

  function recommend(args) {
    const parsed = entityArgs(args, [], ["CAT"]);
    if (parsed.error !== null) {
      return { lines: [], error: parsed.error };
    }
    const event = registry.getEvent(parsed.eid);
    if (event === undefined) {
      return { lines: [], error: "ERR NOTFOUND" };
    }
    let categories;
    if (parsed.values.has("CAT")) {
      const category = lexer.decodeEnum(parsed.values.get("CAT"), domain.CATEGORIES);
      if (category.error !== null) {
        return { lines: [], error: category.error };
      }
      categories = [category.value];
    } else if (event.prefs.length > 0) {
      categories = event.prefs;
    } else {
      categories = domain.CATEGORIES;
    }
    const lines = [];
    let matched = 0;
    for (const category of categories) {
      const best = search.pickBest(registry, event, category);
      if (best === null) {
        lines.push(metrics.renderRec(category, null, 0, 0));
      } else {
        matched += 1;
        const score = domain.scoreVendor(event, best);
        lines.push(metrics.renderRec(category, best.vid, score, best.fee));
      }
    }
    lines.push("OK RECOMMEND " + matched + " " + categories.length);
    return { lines, error: null };
  }

  function book(args) {
    const parsed = entityArgs(args, ["VENDOR"]);
    if (parsed.error !== null) {
      return { lines: [], error: parsed.error };
    }
    const event = registry.getEvent(parsed.eid);
    if (event === undefined) {
      return { lines: [], error: "ERR NOTFOUND" };
    }
    const vendor = registry.getVendor(parsed.values.get("VENDOR"));
    if (vendor === undefined) {
      return { lines: [], error: "ERR NOTFOUND" };
    }
    const bookings = registry.bookingsFor(parsed.eid);
    if (bookings.some((booking) => booking.vid === vendor.vid)) {
      return { lines: [], error: "ERR DUP" };
    }
    if (bookings.some((booking) => booking.category === vendor.category)) {
      return { lines: [], error: "ERR DUP" };
    }
    if (vendor.capacity < event.guests) {
      return { lines: [], error: "ERR CAPACITY" };
    }
    const spent = bookings.reduce((total, booking) => total + booking.fee, 0);
    if (spent + vendor.fee > event.budget) {
      return { lines: [], error: "ERR BUDGET" };
    }
    journal.record(registry.snapshot());
    registry.addBooking({
      eid: parsed.eid,
      vid: vendor.vid,
      category: vendor.category,
      fee: vendor.fee,
    });
    const remain = event.budget - spent - vendor.fee;
    return {
      lines: ["OK BOOK " + parsed.eid + " " + vendor.vid + " remain=" + remain],
      error: null,
    };
  }

  function filter(args) {
    const parsed = lexer.parseKeyValues(args);
    if (parsed.error !== null) {
      return { lines: [], error: parsed.error };
    }
    const keyError = lexer.checkKeys(
      parsed.values,
      ["CAT"],
      ["MAXFEE", "MINRATING", "MINCAP", "SORT"]
    );
    if (keyError !== null) {
      return { lines: [], error: keyError };
    }
    const category = lexer.decodeEnum(parsed.values.get("CAT"), domain.CATEGORIES);
    if (category.error !== null) {
      return { lines: [], error: category.error };
    }
    let maxfee = null;
    if (parsed.values.has("MAXFEE")) {
      const decoded = lexer.decodeInt(parsed.values.get("MAXFEE"), 0, 100000000);
      if (decoded.error !== null) {
        return { lines: [], error: decoded.error };
      }
      maxfee = decoded.value;
    }
    let minrating = null;
    if (parsed.values.has("MINRATING")) {
      const decoded = lexer.decodeInt(parsed.values.get("MINRATING"), 0, 100);
      if (decoded.error !== null) {
        return { lines: [], error: decoded.error };
      }
      minrating = decoded.value;
    }
    let mincap = null;
    if (parsed.values.has("MINCAP")) {
      const decoded = lexer.decodeInt(parsed.values.get("MINCAP"), 0, 10000);
      if (decoded.error !== null) {
        return { lines: [], error: decoded.error };
      }
      mincap = decoded.value;
    }
    const mode = parsed.values.has("SORT") ? parsed.values.get("SORT") : "fee";
    const decodedMode = lexer.decodeEnum(mode, domain.SORT_MODES);
    if (decodedMode.error !== null) {
      return { lines: [], error: decodedMode.error };
    }
    const rows = search.filterVendors(
      registry, category.value, maxfee, minrating, mincap, decodedMode.value
    );
    const lines = rows.map((offer) => metrics.renderVendor(offer));
    lines.push("OK FILTER " + rows.length);
    return { lines, error: null };
  }

  function report(args) {
    if (args.length !== 1) {
      return { lines: [], error: "ERR ARG" };
    }
    const eid = lexer.decodeId(args[0]);
    if (eid.error !== null) {
      return { lines: [], error: eid.error };
    }
    const event = registry.getEvent(eid.value);
    if (event === undefined) {
      return { lines: [], error: "ERR NOTFOUND" };
    }
    return { lines: metrics.reportLines(registry, event), error: null };
  }

  function rollback(args) {
    if (args.length !== 1) {
      return { lines: [], error: "ERR ARG" };
    }
    const count = lexer.decodeInt(args[0], 1, 1000000);
    if (count.error !== null) {
      return { lines: [], error: count.error };
    }
    const rollbackError = journal.rollback(count.value, registry);
    if (rollbackError !== null) {
      return { lines: [], error: rollbackError };
    }
    return {
      lines: ["OK ROLLBACK " + count.value + " depth=" + journal.depth()],
      error: null,
    };
  }

  return { register, vendor, recommend, book, filter, report, rollback };
}

module.exports = { createEngine };
