"""Predicate-based listing and range filtering."""

from parser import parse_uint, split_filter, valid_form, valid_name


def parse_filters(args):
    filters = {
        "culture": None,
        "form": None,
        "maxdur": None,
        "minrating": None,
    }
    for token in args:
        key, value = split_filter(token)
        if key is None:
            return None, "FILTER"
        if key == "culture":
            if not valid_name(value):
                return None, "CULTURE"
            filters["culture"] = value
        elif key == "form":
            if not valid_form(value):
                return None, "FORM"
            filters["form"] = value
        elif key == "maxdur":
            number = parse_uint(value)
            if number is None or number > 600:
                return None, "DURATION"
            filters["maxdur"] = number
        elif key == "minrating":
            number = parse_uint(value)
            if number is None or number > 100:
                return None, "RATING"
            filters["minrating"] = number
        else:
            return None, "FILTER"
    return filters, ""


def matches(record, filters):
    if filters["culture"] is not None and record.culture != filters["culture"]:
        return False
    if filters["form"] is not None and record.form != filters["form"]:
        return False
    if filters["maxdur"] is not None and record.duration > filters["maxdur"]:
        return False
    if filters["minrating"] is not None and record.rating < filters["minrating"]:
        return False
    return True


def list_records(store, filters):
    selected = []
    for record in store.records:
        if matches(record, filters):
            selected.append(record)
    selected.sort(key=lambda record: record.id)
    return selected
