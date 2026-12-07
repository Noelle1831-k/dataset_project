"use strict";

const { reservationCounts, rateBp } = require("./domain");

function eventReport(event) {
  const counts = reservationCounts(event);
  return {
    event: event.id,
    capacity: event.capacity,
    total: counts.total,
    yes: counts.yes,
    no: counts.no,
    wait: counts.wait,
    fill_bp: rateBp(counts.yes, event.capacity),
    attendance_bp: rateBp(counts.yes, counts.total),
  };
}

function formatReport(report) {
  return `event=${report.event} capacity=${report.capacity} total=${report.total} ` +
    `yes=${report.yes} no=${report.no} wait=${report.wait} ` +
    `fill_bp=${report.fill_bp} attendance_bp=${report.attendance_bp}`;
}

function formatRank(position, row) {
  return `rank=${position} event=${row.id} yes=${row.yes} fill_bp=${row.fill_bp}`;
}

module.exports = { eventReport, formatReport, formatRank };
