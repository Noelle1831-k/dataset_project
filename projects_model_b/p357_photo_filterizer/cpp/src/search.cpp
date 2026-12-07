#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool id_less(const Photo &left, const Photo &right) {
    return left.photo_id < right.photo_id;
}
}

bool engine::passes(const Photo &photo, const string &filter_name, i64 minimum, i64 maximum) {
    if (!filter_name.empty() && photo.filter_name != filter_name) {
        return false;
    }
    if (minimum >= 0 && photo.intensity < minimum) {
        return false;
    }
    if (maximum >= 0 && photo.intensity > maximum) {
        return false;
    }
    return true;
}

vector<Photo> engine::select_photos(const vector<Photo> &photos, const string &filter_name,
                                    i64 minimum, i64 maximum) {
    vector<Photo> chosen;
    for (const Photo &photo : photos) {
        if (passes(photo, filter_name, minimum, maximum)) {
            chosen.push_back(photo);
        }
    }
    return chosen;
}

vector<Photo> engine::order_photos(vector<Photo> photos, const string &order) {
    if (order == "score") {
        sort(photos.begin(), photos.end(), [](const Photo &left, const Photo &right) {
            if (left.score() != right.score()) {
                return left.score() < right.score();
            }
            return id_less(left, right);
        });
    } else if (order == "intensity") {
        sort(photos.begin(), photos.end(), [](const Photo &left, const Photo &right) {
            if (left.intensity != right.intensity) {
                return left.intensity < right.intensity;
            }
            return id_less(left, right);
        });
    } else {
        sort(photos.begin(), photos.end(), id_less);
    }
    return photos;
}

vector<Photo> engine::leaderboard(vector<Photo> photos, i64 top) {
    sort(photos.begin(), photos.end(), [](const Photo &left, const Photo &right) {
        if (left.score() != right.score()) {
            return left.score() > right.score();
        }
        if (left.revisions != right.revisions) {
            return left.revisions > right.revisions;
        }
        return id_less(left, right);
    });
    if (top < 0) {
        return {};
    }
    i64 limit = min<i64>(top, static_cast<i64>(photos.size()));
    return vector<Photo>(photos.begin(), photos.begin() + static_cast<size_t>(limit));
}

vector<Photo> engine::truncate(vector<Photo> photos, i64 top) {
    if (top < 0) {
        return {};
    }
    i64 limit = min<i64>(top, static_cast<i64>(photos.size()));
    return vector<Photo>(photos.begin(), photos.begin() + static_cast<size_t>(limit));
}
