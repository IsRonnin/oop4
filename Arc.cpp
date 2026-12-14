#include "Arc.h"

#include <iomanip>
#include <limits>
#include <sstream>
#include <utility>

using namespace std;

Arc::Arc() : Line(), radius_(nullptr), clockwise_(nullptr) {}

Arc::Arc(Point start, Point end, Point center, double radius, bool clockwise) : Arc() {
    Line::operator=(Line(start, end, center));
    radius_ = new double(radius < 0 ? 0 : radius);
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

string Arc::ToString() const {
    ostringstream text;
    text << "Arc: " << coordinates() << ", radius " << radius()
         << ", " << (clockwise() ? "clockwise" : "counterclockwise");
    return text.str();
}

istream& operator>>(istream& input, Arc& arc) {
    Arc result;
    double radius{};
    int direction{};
    if (!(input >> static_cast<Line&>(result) >> radius >> direction)) {
        return input;
    }
    if (radius < 0 || (direction != 0 && direction != 1)) {
        input.setstate(ios::failbit);
        return input;
    }

    result.radius_ = new double(radius);
    result.clockwise_ = new bool(direction == 1);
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
