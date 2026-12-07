#include "common.hpp"

namespace engine {

namespace {

constexpr i64 kCanvasArea = 1000LL * 1000LL;

int percentile_index(int count, int numerator, int denominator) {
    int index = (numerator * count + denominator - 1) / denominator - 1;
    if (index < 0) {
        index = 0;
    }
    if (index > count - 1) {
        index = count - 1;
    }
    return index;
}

int median_width(const vector<int>& widths) {
    const int size = static_cast<int>(widths.size());
    if (size == 0) {
        return 0;
    }
    const int middle = size / 2;
    if (size % 2 == 1) {
        return widths[static_cast<std::size_t>(middle)];
    }
    return (widths[static_cast<std::size_t>(middle - 1)] +
            widths[static_cast<std::size_t>(middle)]) / 2;
}

}  // namespace

vector<string> render_report(const Registry& registry) {
    int element_count = 0;
    int edge_count = 0;
    i64 area = 0;
    registry.totals(element_count, edge_count, area);
    vector<int> widths;
    for (const Element& element : registry.elements()) {
        widths.push_back(element.w);
    }
    std::sort(widths.begin(), widths.end());
    i64 total_width = 0;
    for (int width : widths) {
        total_width += width;
    }
    const i64 mean_width = element_count == 0 ? 0 : total_width / element_count;
    int outliers = 0;
    for (int width : widths) {
        if (width > mean_width) {
            outliers += 1;
        }
    }
    int p90 = 0;
    if (element_count > 0) {
        p90 = widths[static_cast<std::size_t>(
            percentile_index(element_count, 9, 10))];
    }
    const i64 density = area * 10000 / kCanvasArea;
    vector<string> lines;
    lines.push_back(
        "OK REPORT elements=" + std::to_string(element_count) +
        " edges=" + std::to_string(edge_count) +
        " rev=" + std::to_string(registry.rev) +
        " area=" + std::to_string(area) +
        " meanw=" + std::to_string(mean_width) +
        " medianw=" + std::to_string(median_width(widths)) +
        " p90w=" + std::to_string(p90) +
        " outliers=" + std::to_string(outliers) +
        " density_bp=" + std::to_string(density));
    for (const string& kind : kinds()) {
        int count = 0;
        i64 kind_area = 0;
        for (const Element& element : registry.elements()) {
            if (element.kind == kind) {
                count += 1;
                kind_area += static_cast<i64>(box_area(element));
            }
        }
        if (count > 0) {
            lines.push_back("KIND kind=" + kind + " count=" + std::to_string(count) +
                            " area=" + std::to_string(kind_area));
        }
    }
    return lines;
}

}  // namespace engine
