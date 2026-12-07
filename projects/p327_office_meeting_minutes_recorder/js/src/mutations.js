"use strict";

const store = require("./store");

const MAX_ATTENDEES = 16;
const MAX_NOTES = 24;

function setMeeting(catalog, meetingId, date, title) {
  const existing = store.findMeeting(catalog, meetingId);
  if (existing !== null) {
    existing.date = date;
    existing.title = title;
    return { err: null, created: false };
  }
  if (catalog.meetings.length >= store.MAX_MEETINGS) {
    return { err: "CAPACITY" };
  }
  store.createMeeting(catalog, meetingId, date, title);
  return { err: null, created: true };
}

function joinMeeting(catalog, meetingId, name, role, weight) {
  const meeting = store.findMeeting(catalog, meetingId);
  if (meeting === null) {
    return { err: "NOT_FOUND" };
  }
  if (meeting.closed) {
    return { err: "CLOSED" };
  }
  for (let index = 0; index < meeting.attendees.length; index += 1) {
    if (meeting.attendees[index].name === name) {
      return { err: "DUPLICATE" };
    }
  }
  if (meeting.attendees.length >= MAX_ATTENDEES) {
    return { err: "CAPACITY" };
  }
  meeting.attendees.push({ name, role, weight });
  return { err: null, count: meeting.attendees.length };
}

function addNote(catalog, meetingId, topic, minutes, duration) {
  const meeting = store.findMeeting(catalog, meetingId);
  if (meeting === null) {
    return { err: "NOT_FOUND" };
  }
  if (meeting.closed) {
    return { err: "CLOSED" };
  }
  for (let index = 0; index < meeting.notes.length; index += 1) {
    if (meeting.notes[index].topic === topic) {
      return { err: "DUPLICATE" };
    }
  }
  if (meeting.notes.length >= MAX_NOTES) {
    return { err: "CAPACITY" };
  }
  meeting.notes.push({ topic, minutes, duration });
  return { err: null, count: meeting.notes.length };
}

function closeMeeting(catalog, meetingId, scoreFn) {
  const meeting = store.findMeeting(catalog, meetingId);
  if (meeting === null) {
    return { err: "NOT_FOUND" };
  }
  if (meeting.closed) {
    return { err: "CLOSED" };
  }
  meeting.closed = true;
  return { err: null, score: scoreFn(meeting) };
}

module.exports = {
  MAX_ATTENDEES,
  MAX_NOTES,
  setMeeting,
  joinMeeting,
  addNote,
  closeMeeting,
};
