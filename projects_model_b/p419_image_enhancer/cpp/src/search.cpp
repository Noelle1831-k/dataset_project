#include "common.hpp"

using namespace std;
using namespace engine;

vector<Image> engine::rank_images(const vector<Image>& images,
                                  const string& metric, const string& order,
                                  int top, int min_width, int max_width) {
    vector<Image> candidates;
    for (const Image& image : images) {
        if (image.w >= min_width && image.w <= max_width) {
            candidates.push_back(image);
        }
    }
    sort(candidates.begin(), candidates.end(), [&](const Image& left, const Image& right) {
        const i64 left_value = metric_value(left, metric);
        const i64 right_value = metric_value(right, metric);
        if (left_value != right_value) {
            return order == "desc" ? left_value > right_value : left_value < right_value;
        }
        return left.id < right.id;
    });
    if (static_cast<int>(candidates.size()) > top) {
        candidates.resize(static_cast<size_t>(top));
    }
    return candidates;
}

vector<string> engine::format_rows(const vector<Image>& images, const string& metric) {
    vector<string> rows;
    for (size_t index = 0; index < images.size(); ++index) {
        ostringstream output;
        output << "ROW " << index + 1 << ' ' << images[index].id << ' '
               << metric_value(images[index], metric);
        rows.push_back(output.str());
    }
    return rows;
}
