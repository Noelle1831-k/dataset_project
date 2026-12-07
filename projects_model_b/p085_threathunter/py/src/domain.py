"""Threat domain constants, record construction, and invariants."""

from lexer import InputError, bounded, decode_id, decode_int, decode_text


STATUSES = ("OPEN", "INVESTIGATING", "MITIGATED", "CLOSED")
SEVERITY_MIN = 1
SEVERITY_MAX = 5
CONFIDENCE_MIN = 0
CONFIDENCE_MAX = 100


def validate_status(status):
    """Return a canonical uppercase status or raise BAD_ARG."""
    if status not in STATUSES:
        raise InputError("BAD_ARG")
    return status


def validate_severity(value):
    """Validate the 1..5 severity band."""
    return bounded(value, SEVERITY_MIN, SEVERITY_MAX)


def validate_confidence(value):
    """Validate the 0..100 confidence percentage."""
    return bounded(value, CONFIDENCE_MIN, CONFIDENCE_MAX)


def risk_score(record):
    """Compute the deterministic alert risk score."""
    return record["severity"] * 200 + record["confidence"]


def make_record(record_id, severity, confidence, status, source, host):
    """Build and validate a fresh threat record dictionary."""
    ident = decode_id(record_id)
    sev = validate_severity(severity)
    conf = validate_confidence(confidence)
    state = validate_status(status)
    return {
        "id": ident,
        "severity": sev,
        "confidence": conf,
        "status": state,
        "source": decode_text(source),
        "host": decode_text(host),
    }


def update_record(record, changes):
    """Return a validated copy of a record with selected field changes."""
    updated = dict(record)
    for key, value in changes.items():
        if key == "severity":
            updated[key] = validate_severity(decode_int(value))
        elif key == "confidence":
            updated[key] = validate_confidence(decode_int(value))
        elif key == "status":
            updated[key] = validate_status(value)
        elif key == "source":
            updated[key] = decode_text(value)
        elif key == "host":
            updated[key] = decode_text(value)
        else:
            raise InputError("BAD_ARG")
    return updated
