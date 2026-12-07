"""State-changing commands and their validation gates."""
from parser import clamp, parse_int, valid_id, valid_text
from store import MAX_CLASSES, MAX_INSTRUCTORS, add_class, add_instructor, booked_count, find_class, find_instructor
from history import push_history


def hire(state, args):
    """Validate and apply an instructor hire."""
    if len(args) != 4:
        return "ERR SYNTAX"
    instructor_id, name = args[0], args[1]
    if not valid_id(instructor_id) or not valid_text(name, 31):
        return "ERR SYNTAX"
    skill = parse_int(args[2], 0, 100)
    rate = parse_int(args[3], 1, 100000)
    if skill is None or rate is None:
        return "ERR RANGE"
    if find_instructor(state, instructor_id) is not None:
        return "ERR DUPLICATE"
    if len(state["instructors"]) >= MAX_INSTRUCTORS:
        return "ERR CAPACITY"
    cost = 100 + rate * 2
    if state["cash"] < cost:
        return "ERR CASH"
    push_history(state, "HIRE " + instructor_id)
    state["cash"] -= cost
    add_instructor(state, instructor_id, name, skill, rate)
    return "OK HIRED " + instructor_id + " " + str(skill) + " cost=" + str(cost)


def open_class(state, args):
    """Validate and apply a class opening."""
    if len(args) != 5:
        return "ERR SYNTAX"
    class_id, title, instructor_id = args[0], args[1], args[2]
    if not valid_id(class_id) or not valid_text(title, 47) or not valid_id(instructor_id):
        return "ERR SYNTAX"
    price = parse_int(args[3], 1, 100000)
    capacity = parse_int(args[4], 1, 20)
    if price is None or capacity is None:
        return "ERR RANGE"
    if find_class(state, class_id) is not None:
        return "ERR DUPLICATE"
    if find_instructor(state, instructor_id) is None:
        return "ERR NOT_FOUND"
    if len(state["classes"]) >= MAX_CLASSES:
        return "ERR CAPACITY"
    cost = 50 + capacity * 10
    if state["cash"] < cost:
        return "ERR CASH"
    push_history(state, "OPEN " + class_id)
    state["cash"] -= cost
    add_class(state, class_id, title, instructor_id, price, capacity)
    return "OK OPENED " + class_id + " cap=" + str(capacity) + " cost=" + str(cost)


def book(state, args):
    """Reserve a seat while preventing duplicates and overbooking."""
    if len(args) != 2:
        return "ERR SYNTAX"
    class_id, student = args[0], args[1]
    if not valid_id(class_id) or not valid_text(student, 31):
        return "ERR SYNTAX"
    record = find_class(state, class_id)
    if record is None:
        return "ERR NOT_FOUND"
    if booked_count(record) >= record["capacity"]:
        return "ERR FULL"
    if student in record["bookings"]:
        return "ERR ALREADY_BOOKED"
    push_history(state, "BOOK " + class_id)
    record["bookings"].append(student)
    return "OK BOOKED " + class_id + " count=" + str(len(record["bookings"]))


def run_class(state, args):
    """Settle one class session with integer payroll and quality math."""
    if len(args) != 1 or not valid_id(args[0]):
        return "ERR SYNTAX"
    class_id = args[0]
    record = find_class(state, class_id)
    if record is None:
        return "ERR NOT_FOUND"
    students = booked_count(record)
    if students == 0:
        return "ERR EMPTY"
    instructor = find_instructor(state, record["instructor_id"])
    if instructor is None:
        return "ERR NOT_FOUND"
    gross = record["price"] * students
    payroll = instructor["rate"] * ((students + 4) // 5)
    quality = clamp(60 + instructor["skill"] // 2 - students * 2 - record["price"] // 500, 0, 100)
    push_history(state, "RUN " + class_id)
    net = gross - payroll
    state["cash"] += net
    state["payroll"] += payroll
    record["bookings"].clear()
    record["sessions"] += 1
    record["revenue"] += gross
    record["students"] += students
    record["quality_sum"] += quality
    instructor["sessions"] += 1
    instructor["revenue"] += gross
    instructor["quality_sum"] += quality
    return ("OK RAN " + class_id + " n=" + str(students) + " gross=" + str(gross) +
            " payroll=" + str(payroll) + " net=" + str(net) + " quality=" + str(quality))
