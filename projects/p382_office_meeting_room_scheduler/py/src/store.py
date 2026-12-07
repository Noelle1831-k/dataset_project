"""Entity containers and complete-state cloning for undo."""


class Room:
    def __init__(self, room_id, capacity, rate):
        self.room_id = room_id
        self.capacity = capacity
        self.rate = rate


class Booking:
    def __init__(self, booking_id, room_id, start, end, attendees, price):
        self.booking_id = booking_id
        self.room_id = room_id
        self.start = start
        self.end = end
        self.attendees = attendees
        self.price = price

    def duration(self):
        return self.end - self.start

    def overlaps(self, start, end):
        return self.start < end and start < self.end


class Store:
    def __init__(self):
        self.rooms = {}
        self.bookings = {}

    def room(self, room_id):
        return self.rooms.get(room_id)

    def booking(self, booking_id):
        return self.bookings.get(booking_id)

    def put_room(self, room):
        self.rooms[room.room_id] = room

    def put_booking(self, booking):
        self.bookings[booking.booking_id] = booking

    def remove_booking(self, booking_id):
        if booking_id in self.bookings:
            del self.bookings[booking_id]
            return True
        return False

    def room_bookings(self, room_id):
        result = []
        for booking in self.bookings.values():
            if booking.room_id == room_id:
                result.append(booking)
        return result

    def active_bookings(self):
        return list(self.bookings.values())

    def room_count(self):
        return len(self.rooms)

    def booking_count(self):
        return len(self.bookings)

    def clone(self):
        copy = Store()
        for room in self.rooms.values():
            copy.rooms[room.room_id] = Room(room.room_id, room.capacity, room.rate)
        for booking in self.bookings.values():
            copy.bookings[booking.booking_id] = Booking(
                booking.booking_id,
                booking.room_id,
                booking.start,
                booking.end,
                booking.attendees,
                booking.price,
            )
        return copy

    def restore(self, snapshot):
        self.rooms = {}
        self.bookings = {}
        for room in snapshot.rooms.values():
            self.rooms[room.room_id] = Room(room.room_id, room.capacity, room.rate)
        for booking in snapshot.bookings.values():
            self.bookings[booking.booking_id] = Booking(
                booking.booking_id,
                booking.room_id,
                booking.start,
                booking.end,
                booking.attendees,
                booking.price,
            )
