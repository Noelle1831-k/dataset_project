"""Track selection and genre-filtered scans."""


def all_predictions(store, classifier):
    results = []
    for track in store.ordered():
        prediction = classifier(track)
        results.append({"track": track, "prediction": prediction})
    return results


def matching(store, genre_filter, classifier):
    results = []
    for track in store.ordered():
        prediction = classifier(track)
        if genre_filter == "ALL" or prediction["genre"] == genre_filter:
            results.append({"track": track, "prediction": prediction})
    return results


def counts_by_genre(store, classifier):
    counts = {}
    for track in store.ordered():
        genre = classifier(track)["genre"]
        counts[genre] = counts.get(genre, 0) + 1
    return counts


def top_genre(counts):
    if not counts:
        return "NONE", 0
    best = "NONE"
    best_count = -1
    for genre in sorted(counts):
        count = counts[genre]
        if count > best_count:
            best = genre
            best_count = count
    return best, best_count


def find_by_id(store, track_id):
    track = store.get(track_id)
    if track is None:
        return None
    return {"track": track, "prediction": None}
