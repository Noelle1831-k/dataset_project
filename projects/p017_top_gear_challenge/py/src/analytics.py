def cmd_stats(state, args):
    if args:
        return "ERR BAD_ARGS"
    count = len(state.cars)
    finished = 0
    total_points = 0
    total_distance = 0
    for car in state.cars:
        finished += car.finished
        total_points += car.points
        total_distance += car.pos
    average = total_points // count if count > 0 else 0
    values = sorted(car.points for car in state.cars)
    if count == 0:
        median = 0
    elif count % 2 == 1:
        median = values[count // 2]
    else:
        middle = count // 2
        median = (values[middle - 1] + values[middle]) // 2
    best_id = "-"
    best_points = 0
    for car in state.cars:
        if best_id == "-" or car.points > best_points:
            best_id = car.cid
            best_points = car.points
        elif car.points == best_points and car.cid < best_id:
            best_id = car.cid
    return (
        f"STATS {count} {finished} {state.retired} {total_points} "
        f"{total_distance} {average} {median} {best_id} {best_points}"
    )
