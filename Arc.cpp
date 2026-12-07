#include "Arc.h"

#include <istream>
#include <ostream>
#include <sstream>
#include <utility>

using namespace std;

Arc::Arc(Point start, Point end, Point center, double radius, bool clockwise) : Arc() {
    Line::operator=(Line(start, end, center));
    radius_ = new double(radius);
    clockwise_ = new bool(clockwise);
}

Arc::Arc(const Arc& other) : Arc() {
    Line::operator=(other);
    radius_ = new double(other.radius_ ? *other.radius_ : 0.0);
    clockwise_ = new bool(other.clockwise_ && *other.clockwise_);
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

string Arc::ToString() const {
    ostringstream text;
    text << "Arc: " << coordinates() << ", radius " << (radius_ ? *radius_ : 0.0)
         << ", " << (clockwise_ && *clockwise_ ? "clockwise" : "counterclockwise");
    return text.str();
}

istream& operator>>(istream& input, Arc& arc) {
    Arc result;
    double radius{};
    int direction{};
    if (input >> static_cast<Line&>(result) >> radius >> direction) {
        if (radius < 0 || (direction != 0 && direction != 1)) {
            input.setstate(ios::failbit);
        } else {
            result.radius_ = new double(radius);
            result.clockwise_ = new bool(direction == 1);
            arc = move(result);
        }
    }
    return input;
}

ostream& operator<<(ostream& output, const Arc& arc) {
    return output << arc.ToString();
}
