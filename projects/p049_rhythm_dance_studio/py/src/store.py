"""Core entity containers and lookup routines."""

MAX_INSTRUCTORS = 64
MAX_CLASSES = 64
MAX_BOOKINGS = 20


def new_state(cash):
    """Create a fresh simulation state with no entities."""
    return {
        "cash": cash,
        "instructors": [],
        "classes": [],
        "payroll": 0,
    }


def find_instructor(state, instructor_id):
    """Linear index lookup; returns None for a missing id."""
    for item in state["instructors"]:
        if item["id"] == instructor_id:
            return item
    return None


def find_class(state, class_id):
    """Linear index lookup for a class record."""
    for item in state["classes"]:
        if item["id"] == class_id:
            return item
    return None


def add_instructor(state, instructor_id, name, skill, rate):
    """Append a validated instructor record."""
    state["instructors"].append({
        "id": instructor_id,
        "name": name,
        "skill": skill,
        "rate": rate,
        "sessions": 0,
        "revenue": 0,
        "quality_sum": 0,
    })
    return state["instructors"][-1]


def add_class(state, class_id, title, instructor_id, price, capacity):
    """Append a validated class record with an empty booking list."""
    state["classes"].append({
        "id": class_id,
        "title": title,
        "instructor_id": instructor_id,
        "price": price,
        "capacity": capacity,
        "bookings": [],
        "sessions": 0,
        "revenue": 0,
        "students": 0,
        "quality_sum": 0,
    })
    return state["classes"][-1]


def booked_count(record):
    """Count reserved seats for one class."""
    return len(record["bookings"])
