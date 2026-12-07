#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::mean_bp(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total * 100 / static_cast<i64>(values.size());
}

i64 engine::percentile(vector<i64> values, i64 rank) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    i64 index = (static_cast<i64>(values.size()) - 1) * rank / 100;
    return values[static_cast<size_t>(index)];
}

i64 engine::median(vector<i64> values) {
    return percentile(std::move(values), 50);
}

string engine::top_filter(const map<string, i64> &counts) {
    string best_name = "none";
    i64 best_count = -1;
    for (const auto &entry : counts) {
        if (entry.second > best_count) {
            best_name = entry.first;
            best_count = entry.second;
        }
    }
    return best_name;
}

string engine::format_photo(const Photo &photo) {
    ostringstream out;
    out << "PHOTO id=" << photo.photo_id << " filter=" << photo.filter_name
        << " intensity=" << photo.intensity << " pixels=" << photo.pixels
        << " score=" << photo.score() << " revisions=" << photo.revisions;
    return out.str();
}

vector<string> engine::format_results(const vector<Photo> &photos) {
    vector<string> lines;
    lines.push_back("RESULT count=" + to_string(photos.size()));
    for (const Photo &photo : photos) {
        lines.push_back(format_photo(photo));
    }
    return lines;
}

vector<string> engine::format_ranking(const vector<Photo> &photos) {
    vector<string> lines;
    lines.push_back("RANKED count=" + to_string(photos.size()));
    for (size_t index = 0; index < photos.size(); ++index) {
        const Photo &photo = photos[index];
        ostringstream out;
        out << "RANK rank=" << (index + 1) << " id=" << photo.photo_id
            << " score=" << photo.score() << " revisions=" << photo.revisions;
        lines.push_back(out.str());
    }
    return lines;
}

string engine::render_report(const Registry &registry, const Journal &journal) {
    vector<Photo> photos = registry.all();
    vector<i64> intensities;
    for (const Photo &photo : photos) {
        intensities.push_back(photo.intensity);
    }
    ostringstream out;
    out << "REPORT photos=" << photos.size() << " edited=" << registry.edit_count()
        << " rollbacks=" << registry.rollback_count()
        << " mean_intensity_bp=" << mean_bp(intensities)
        << " median_intensity=" << median(intensities)
        << " p90_intensity=" << percentile(intensities, 90)
        << " total_pixels=" << registry.total_pixels()
        << " top_filter=" << top_filter(registry.filter_counts())
        << " history=" << journal.total_depth();
    return out.str();
}
