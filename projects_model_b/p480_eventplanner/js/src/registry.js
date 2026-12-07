"use strict";

function createRegistry() {
  let events = new Map();
  let vendors = new Map();
  let bookings = [];
  let counters = { events: 0, vendors: 0, bookings: 0, rollbacks: 0 };

  function addEvent(event) {
    if (events.has(event.eid)) {
      return "ERR DUP";
    }
    events.set(event.eid, event);
    counters.events += 1;
    return null;
  }

  function addVendor(vendor) {
    if (vendors.has(vendor.vid)) {
      return "ERR DUP";
    }
    vendors.set(vendor.vid, vendor);
    counters.vendors += 1;
    return null;
  }

  function addBooking(booking) {
    bookings.push(booking);
    counters.bookings += 1;
    return null;
  }

  function getEvent(eid) {
    return events.get(eid);
  }

  function getVendor(vid) {
    return vendors.get(vid);
  }

  function bookingsFor(eid) {
    return bookings.filter((booking) => booking.eid === eid);
  }

  function bookedVendorIds(eid) {
    return new Set(bookingsFor(eid).map((booking) => booking.vid));
  }

  function bookedCategories(eid) {
    return new Set(bookingsFor(eid).map((booking) => booking.category));
  }

  function spent(eid) {
    return bookingsFor(eid).reduce((total, booking) => total + booking.fee, 0);
  }

  function listVendors() {
    return Array.from(vendors.values());
  }

  function snapshot() {
    return {
      events: new Map(events),
      vendors: new Map(vendors),
      bookings: bookings.slice(),
      counters: { ...counters },
    };
  }

  function restore(state) {
    events = new Map(state.events);
    vendors = new Map(state.vendors);
    bookings = state.bookings.slice();
    counters = { ...state.counters };
  }

  function noteRollback() {
    counters.rollbacks += 1;
  }

  function getCounters() {
    return { ...counters };
  }

  return {
    addEvent,
    addVendor,
    addBooking,
    getEvent,
    getVendor,
    bookingsFor,
    bookedVendorIds,
    bookedCategories,
    spent,
    listVendors,
    snapshot,
    restore,
    noteRollback,
    getCounters,
  };
}

module.exports = { createRegistry };
