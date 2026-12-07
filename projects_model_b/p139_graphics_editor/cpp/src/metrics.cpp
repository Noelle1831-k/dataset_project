#include "common.hpp"
#include <numeric>
#include <sstream>

using namespace std;

namespace engine {

i64 metricValue(const Image& image, const string& field) {
    if (field == "w") return image.width;
    if (field == "h") return image.height;
    if (field == "rev") return image.revision;
    return ink(image);
}

string renderRow(const Image& image) {
    ostringstream output;
    output << "ROW id=" << image.id << " w=" << image.width
           << " h=" << image.height << " rev=" << image.revision
           << " ink=" << ink(image) << " state=" << stateName(image);
    return output.str();
}

bool intFieldValue(const Image& image, const string& field, i64& value) {
    if (field == "w") value = image.width;
    else if (field == "h") value = image.height;
    else if (field == "bg") value = image.bg;
    else if (field == "bright") value = image.bright;
    else if (field == "contrast") value = image.contrast;
    else if (field == "rev") value = image.revision;
    else if (field == "texts") value = image.texts;
    else if (field == "textlen") value = image.textlen;
    else if (field == "shapes") value = image.shapes;
    else if (field == "area") value = image.area;
    else if (field == "ink") value = ink(image);
    else return false;
    return true;
}

MetricsCalculator::MetricsCalculator(const Registry& registry)
    : registry_(registry) {}

string MetricsCalculator::inspect(const Image& image) const {
    ostringstream output;
    output << "IMAGE id=" << image.id << " state=" << stateName(image)
           << " w=" << image.width << " h=" << image.height
           << " bg=" << image.bg << " bright=" << image.bright
           << " contrast=" << image.contrast << " rot=" << image.rotation
           << " filter=" << image.filterName << " texts=" << image.texts
           << " textlen=" << image.textlen << " shapes=" << image.shapes
           << " area=" << image.area << " ink=" << ink(image)
           << " rev=" << image.revision << " hash=" << image.checksum;
    return output.str();
}

string MetricsCalculator::stats() const {
    vector<Image> images = registry_.allItems();
    vector<Image> active = registry_.activeItems();
    i64 total = static_cast<i64>(images.size());
    i64 totalActive = static_cast<i64>(active.size());
    i64 removed = total - totalActive;
    vector<i64> widths;
    i64 widthSum = 0;
    i64 revisionSum = 0;
    i64 maxRevision = 0;
    for (const Image& image : images) {
        widths.push_back(image.width);
        widthSum += image.width;
        revisionSum += image.revision;
        maxRevision = max(maxRevision, image.revision);
    }
    sort(widths.begin(), widths.end());
    i64 meanWidth = total == 0 ? 0 : widthSum / total;
    i64 medianWidth = total == 0 ? 0 : widths[(total - 1) / 2];
    i64 p90Width = total == 0 ? 0 : widths[((total - 1) * 90) / 100];
    i64 meanRevision = total == 0 ? 0 : revisionSum / total;
    i64 inksum = 0;
    for (const Image& image : active) {
        inksum += ink(image);
    }
    i64 meanInk = totalActive == 0 ? 0 : inksum / totalActive;
    i64 outliers = 0;
    for (const Image& image : active) {
        if (ink(image) > meanInk) outliers += 1;
    }
    i64 filters = static_cast<i64>(registry_.filterCounts().size());
    ostringstream output;
    output << "STATS total=" << total << " active=" << totalActive
           << " removed=" << removed << " mean_w=" << meanWidth
           << " median_w=" << medianWidth << " p90_w=" << p90Width
           << " mean_rev=" << meanRevision << " max_rev=" << maxRevision
           << " inksum=" << inksum << " outliers=" << outliers
           << " filters=" << filters;
    return output.str();
}

}  // namespace engine
