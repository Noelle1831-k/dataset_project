"use strict";

const MAX_MEETINGS = 64;

function newCatalog() {
  return { meetings: [] };
}

function cloneMeeting(meeting) {
  const attendees = [];
  for (let index = 0; index < meeting.attendees.length; index += 1) {
    const attendee = meeting.attendees[index];
    attendees.push({ name: attendee.name, role: attendee.role, weight: attendee.weight });
  }
  const notes = [];
  for (let index = 0; index < meeting.notes.length; index += 1) {
    const note = meeting.notes[index];
    notes.push({ topic: note.topic, minutes: note.minutes, duration: note.duration });
  }
  return {
    id: meeting.id,
    date: meeting.date,
    title: meeting.title,
    closed: meeting.closed,
    attendees,
    notes,
  };
}

function cloneCatalog(catalog) {
  const meetings = [];
  for (let index = 0; index < catalog.meetings.length; index += 1) {
    meetings.push(cloneMeeting(catalog.meetings[index]));
  }
  return { meetings };
}

function findMeeting(catalog, meetingId) {
  for (let index = 0; index < catalog.meetings.length; index += 1) {
    const meeting = catalog.meetings[index];
    if (meeting.id === meetingId) {
      return meeting;
    }
  }
  return null;
}

function createMeeting(catalog, meetingId, date, title) {
  const meeting = {
    id: meetingId,
    date,
    title,
    closed: false,
    attendees: [],
    notes: [],
  };
  catalog.meetings.push(meeting);
  return meeting;
}

function attendeeTotal(meeting) {
  let total = 0;
  for (let index = 0; index < meeting.attendees.length; index += 1) {
    total += meeting.attendees[index].weight;
  }
  return total;
}

function noteTotals(meeting) {
  let minutes = 0;
  let duration = 0;
  for (let index = 0; index < meeting.notes.length; index += 1) {
    minutes += meeting.notes[index].minutes;
    duration += meeting.notes[index].duration;
  }
  return { minutes, duration };
}

function statusText(meeting) {
  return meeting.closed ? "CLOSED" : "OPEN";
}

module.exports = {
  MAX_MEETINGS,
  newCatalog,
  cloneMeeting,
  cloneCatalog,
  findMeeting,
  createMeeting,
  attendeeTotal,
  noteTotals,
  statusText,
};
