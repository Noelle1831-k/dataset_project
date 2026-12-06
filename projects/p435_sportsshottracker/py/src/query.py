def select_shots(store, player, status):
    chosen = []
    for shot in store.active():
        if player != "*" and shot["player"] != player:
            continue
        if status == 1 and shot["made"] != 1:
            continue
        if status == 2 and shot["made"] != 0:
            continue
        chosen.append(shot)
    chosen.sort(key=lambda item: (item["distance"], item["id"]))
    return chosen


def list_shots(store, player, status):
    chosen = select_shots(store, player, status)
    for shot in chosen:
        print(
            "SHOT {} {} {} {} {}".format(
                shot["id"],
                shot["player"],
                ("2PT", "3PT", "FT")[shot["type"]],
                shot["distance"],
                shot["made"],
            )
        )
    print("TOTAL {}".format(len(chosen)))
    return len(chosen)
