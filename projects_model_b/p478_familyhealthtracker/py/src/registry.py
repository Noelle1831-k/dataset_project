"""Indexed member repository and appointment collection."""
from domain import Appointment, Member

MAX_MEMBERS = 256


class Repository:
    """Stores members by id and appointments in insertion order."""

    def __init__(self):
        self.members = {}
        self.appointments = []
        self.next_appointment = 1

    def add_member(self, member):
        """Insert a member unless the identifier already exists."""
        if member.id in self.members or len(self.members) >= MAX_MEMBERS:
            return False
        self.members[member.id] = member
        return True

    def get_member(self, member_id):
        """Look up a profile by identifier."""
        return self.members.get(member_id)

    def remove_member(self, member_id):
        """Delete a member and all of their scheduled items."""
        if member_id not in self.members:
            return False
        del self.members[member_id]
        self.appointments = [a for a in self.appointments if a.member_id != member_id]
        return True

    def ordered_members(self):
        """Return a deterministic id-ordered member view."""
        return [self.members[key] for key in sorted(self.members)]

    def schedule(self, member_id, kind, day, title):
        """Append an appointment and consume the next sequence number."""
        appointment = Appointment(self.next_appointment, member_id, kind, day, title)
        self.next_appointment += 1
        self.appointments.append(appointment)
        return appointment

    def appointments_for(self, member_id):
        """List appointments for one member, ordered by day then sequence."""
        rows = [a for a in self.appointments if a.member_id == member_id]
        return sorted(rows, key=lambda a: (a.day, a.seq))

    def snapshot(self):
        """Deep-copy the complete observable ledger state."""
        members = {}
        for key, m in self.members.items():
            members[key] = Member(m.id, m.name, m.age, m.role, m.weight10,
                                  m.height_cm, m.goal, m.bp_sys, m.bp_dia,
                                  m.steps, m.logs)
        rows = [Appointment(a.seq, a.member_id, a.kind, a.day, a.title)
                for a in self.appointments]
        return {"members": members, "appointments": rows,
                "next_appointment": self.next_appointment}

    def restore(self, snapshot):
        """Replace live state from a previously recorded snapshot."""
        self.members = snapshot["members"]
        self.appointments = snapshot["appointments"]
        self.next_appointment = snapshot["next_appointment"]
