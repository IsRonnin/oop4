#include <array>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

using Point = std::array<double, 2>;
using std::cin;
using std::cout;
using std::istream;
using std::ostream;
using std::string;
using std::swap;

class Line {
    Point* start_ = nullptr;
    Point* end_ = nullptr;
    Point* center_ = nullptr;

protected:
    string coordinates() const {
        const Point start = start_ ? *start_ : Point{};
        const Point end = end_ ? *end_ : Point{};
        const Point center = center_ ? *center_ : Point{};
        std::ostringstream text;
        text << "start (" << start[0] << ", " << start[1] << "), "
             << "end (" << end[0] << ", " << end[1] << "), "
             << "center (" << center[0] << ", " << center[1] << ')';
        return text.str();
    }

public:
    Line() = default;

    Line(Point start, Point end, Point center) : Line() {
        start_ = new Point(start);
        end_ = new Point(end);
        center_ = new Point(center);
    }

    Line(const Line& other)
        : Line(other.start_ ? *other.start_ : Point{},
               other.end_ ? *other.end_ : Point{},
               other.center_ ? *other.center_ : Point{}) {}

    Line(Line&& other) noexcept : Line() {
        *this = std::move(other);
    }

    virtual ~Line() {
        delete start_;
        delete end_;
        delete center_;
    }

    Line& operator=(const Line& other) {
        return *this = Line(other);
    }

    Line& operator=(Line&& other) noexcept {
        swap(start_, other.start_);
        swap(end_, other.end_);
        swap(center_, other.center_);
        return *this;
    }

    virtual string ToString() const {
        return "Line: " + coordinates();
    }

    friend istream& operator>>(istream& input, Line& line) {
        Point start{}, end{}, center{};
        if (input >> start[0] >> start[1] >> end[0] >> end[1] >> center[0] >> center[1]) {
            line = Line(start, end, center);
        }
        return input;
    }

    friend ostream& operator<<(ostream& output, const Line& line) {
        return output << line.ToString();
    }
};

class Arc : public Line {
    double* radius_ = nullptr;
    bool* clockwise_ = nullptr;

public:
    Arc() = default;

    Arc(Point start, Point end, Point center, double radius, bool clockwise) : Arc() {
        Line::operator=(Line(start, end, center));
        radius_ = new double(radius);
        clockwise_ = new bool(clockwise);
    }

    Arc(const Arc& other) : Arc() {
        Line::operator=(other);
        radius_ = new double(other.radius_ ? *other.radius_ : 0.0);
        clockwise_ = new bool(other.clockwise_ && *other.clockwise_);
    }

    Arc(Arc&& other) noexcept : Arc() {
        *this = std::move(other);
    }

    ~Arc() override {
        delete radius_;
        delete clockwise_;
    }

    Arc& operator=(const Arc& other) {
        return *this = Arc(other);
    }

    Arc& operator=(Arc&& other) noexcept {
        Line::operator=(std::move(other));
        swap(radius_, other.radius_);
        swap(clockwise_, other.clockwise_);
        return *this;
    }

    string ToString() const override {
        std::ostringstream text;
        text << "Arc: " << coordinates() << ", radius " << (radius_ ? *radius_ : 0.0)
             << ", " << (clockwise_ && *clockwise_ ? "clockwise" : "counterclockwise");
        return text.str();
    }

    friend istream& operator>>(istream& input, Arc& arc) {
        Arc result;
        double radius{};
        int direction{};
        if (input >> static_cast<Line&>(result) >> radius >> direction) {
            if (radius < 0 || (direction != 0 && direction != 1)) {
                input.setstate(std::ios::failbit);
            } else {
                result.radius_ = new double(radius);
                result.clockwise_ = new bool(direction == 1);
                arc = std::move(result);
            }
        }
        return input;
    }

    friend ostream& operator<<(ostream& output, const Arc& arc) {
        return output << arc.ToString();
    }
};

int main() {
    Line line;
    Arc arc;
    cout << "Line: enter start, end and center coordinates (x y): ";
    if (!(cin >> line)) {
        return 1;
    }
    cout << "Arc: enter start, end, center, radius and direction (1 clockwise, 0 counterclockwise): ";
    if (!(cin >> arc)) {
        return 1;
    }
    cout << line << '\n' << arc << '\n';
}
