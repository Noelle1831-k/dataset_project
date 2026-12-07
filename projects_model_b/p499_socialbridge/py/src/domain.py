"""Profile and mentorship entity builders with invariant checks."""

ROLE_STUDENT = "student"
ROLE_PRO = "pro"
ROLES = (ROLE_STUDENT, ROLE_PRO)
REQUEST_PENDING = "pending"
REQUEST_ACCEPTED = "accepted"
REQUEST_DECLINED = "declined"
REQUEST_STATUSES = (REQUEST_PENDING, REQUEST_ACCEPTED, REQUEST_DECLINED)
MAX_YOE = 60
MAX_CAPACITY = 10


def build_profile(uid, name, role, field, city, yoe, capacity):
    """Construct a normalized profile dictionary."""
    if role == ROLE_STUDENT:
        if yoe != 0 or capacity != 0:
            raise ValueError("students require yoe=0 and capacity=0")
    else:
        if yoe < 0 or yoe > MAX_YOE:
            raise ValueError("professional yoe is out of range")
        if capacity < 0 or capacity > MAX_CAPACITY:
            raise ValueError("capacity is out of range")
    return {
        "id": uid,
        "name": name,
        "role": role,
        "field": field,
        "city": city,
        "yoe": yoe,
        "capacity": capacity,
        "active": True,
    }


def build_request(rid, mentor, mentee):
    """Construct a pending mentorship request."""
    return {
        "rid": rid,
        "mentor": mentor,
        "mentee": mentee,
        "status": REQUEST_PENDING,
    }


def profile_score(profile, accepted, declined):
    """Integer ranking score; never negative."""
    base = 100 * profile["yoe"] + 10 * profile["capacity"]
    value = base + 5 * accepted - 2 * declined
    return value if value > 0 else 0


def public_row(profile, accepted, declined):
    """Render a canonical key=value profile row."""
    return (
        "id={0} name={1} role={2} field={3} city={4} yoe={5} capacity={6} "
        "accepted={7} declined={8} score={9}"
    ).format(
        profile["id"],
        profile["name"],
        profile["role"],
        profile["field"],
        profile["city"],
        profile["yoe"],
        profile["capacity"],
        accepted,
        declined,
        profile_score(profile, accepted, declined),
    )


def clone_profile(profile):
    """Copy a profile so journal snapshots cannot alias live state."""
    return dict(profile)


def clone_request(request):
    """Copy a request so journal snapshots cannot alias live state."""
    return dict(request)
