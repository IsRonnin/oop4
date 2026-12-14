#include "Arc.h"

#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>
#include <utility>

using namespace std;

Arc::Arc() : Line(), radius_(nullptr), clockwise_(nullptr) {}

Arc::Arc(Point start, Point end, double radius, bool clockwise) : Arc() {
    const double chord = hypot(end[0] - start[0], end[1] - start[1]);
    if (!isfinite(chord) || !isfinite(radius) || chord == 0 || radius <= 0 || radius < chord / 2) {
        return;
    }

    Line::operator=(Line(start, end));
    radius_ = new double(radius);
    clockwise_ = new bool(clockwise);
}

Arc::Arc(const Arc& other) : Arc() {
    Line::operator=(other);
    radius_ = new double(other.radius());
    clockwise_ = new bool(other.clockwise());
}

Arc::Arc(Arc&& other) noexcept : Arc() {
    *this = move(other);
}

Arc::~Arc() {
    delete radius_;
    delete clockwise_;
}

Arc& Arc::operator=(const Arc& other) {
    return *this = Arc(other);
}

Arc& Arc::operator=(Arc&& other) noexcept {
    Line::operator=(move(other));
    swap(radius_, other.radius_);
    swap(clockwise_, other.clockwise_);
    return *this;
}

double Arc::radius() const {
    return radius_ ? *radius_ : 0.0;
}

bool Arc::clockwise() const {
    return clockwise_ && *clockwise_;
}

Point Arc::center() const {
    const Point a = start();
    const Point b = end();
    const Point middle = Line::center();
    const double dx = b[0] - a[0];
    const double dy = b[1] - a[1];
    const double chord = hypot(dx, dy);
    if (chord == 0) {
        return middle;
    }

    const double half = chord / 2;
    const double r = radius();
    const double height = r * sqrt((r - half) / r * (1 + half / r));
    const double offset = clockwise() ? -height : height;
    return {
        middle[0] - dy / chord * offset,
        middle[1] + dx / chord * offset
    };
}

string Arc::ToString() const {
    ostringstream text;
    text << "Arc: " << coordinates() << ", radius " << radius()
         << ", " << (clockwise() ? "clockwise" : "counterclockwise");
    return text.str();
}

istream& operator>>(istream& input, Arc& arc) {
    Point start{}, end{};
    double radius{};
    int direction{};
    if (!(input >> start[0] >> start[1] >> end[0] >> end[1] >> radius >> direction)) {
        return input;
    }
    if (direction != 0 && direction != 1) {
        input.setstate(ios::failbit);
        return input;
    }

    Arc result(start, end, radius, direction == 1);
    const bool empty = start == Point{} && end == Point{} && radius == 0 && direction == 0;
    if (!result.radius_ && !empty) {
        input.setstate(ios::failbit);
        return input;
    }
    arc = move(result);
    return input;
}

ostream& operator<<(ostream& output, const Arc& arc) {
    const auto precision = output.precision();
    output << static_cast<const Line&>(arc) << ' '
           << setprecision(numeric_limits<double>::max_digits10)
           << arc.radius() << ' ' << static_cast<int>(arc.clockwise());
    output.precision(precision);
    return output;
}
