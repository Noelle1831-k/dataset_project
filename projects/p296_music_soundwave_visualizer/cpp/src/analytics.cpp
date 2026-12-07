#include "app.hpp"

std::vector<std::string> show_lines(const Track &track) {
    Metrics metrics = compute_metrics(track);
    std::vector<std::string> lines;
    std::string head = "TRACK " + track.id + " " + track.title + " " + track.style;
    head += " rate=" + std::to_string(track.rate);
    head += " zoom=" + std::to_string(track.zoom);
    head += " pan=" + std::to_string(track.pan);
    head += " rot=" + std::to_string(track.rot);
    lines.push_back(head);
    std::string metric = "METRIC count=" + std::to_string(metrics.count);
    metric += " peak=" + std::to_string(metrics.peak);
    metric += " energy=" + std::to_string(metrics.energy);
    metric += " mean=" + std::to_string(metrics.mean);
    metric += " rms=" + std::to_string(metrics.rms);
    metric += " zcr=" + std::to_string(metrics.zcr);
    metric += " crest=" + std::to_string(metrics.crest);
    metric += " median=" + std::to_string(metrics.median);
    lines.push_back(metric);
    lines.push_back("WAVE " + track.id + " " + render_wave(track));
    return lines;
}

std::string stats_line(const Store &store) {
    int count = static_cast<int>(store.tracks.size());
    int total_samples = 0;
    long long total_energy = 0;
    int peak = 0;
    for (size_t index = 0; index < store.tracks.size(); index += 1) {
        const Track &track = store.tracks[index];
        total_samples += static_cast<int>(track.samples.size());
        total_energy += track_energy(track);
        int current = track_peak(track);
        if (current > peak) {
            peak = current;
        }
    }
    int avg_count = count > 0 ? total_samples / count : 0;
    const Track *best = best_track(store);
    std::string top_id = best != NULL ? best->id : "-";
    std::string line = "STATS tracks=" + std::to_string(count);
    line += " samples=" + std::to_string(total_samples);
    line += " energy=" + std::to_string(total_energy);
    line += " peak=" + std::to_string(peak);
    line += " avg_count=" + std::to_string(avg_count);
    line += " top=" + top_id;
    return line;
}
