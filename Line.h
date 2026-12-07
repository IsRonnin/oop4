#pragma once

#include <array>
#include <iosfwd>
#include <string>

using namespace std;

using Point = array<double, 2>;

class Line {
    Point* start_ = nullptr;
    Point* end_ = nullptr;
    Point* center_ = nullptr;

protected:
    string coordinates() const;

public:
    Line() = default;
    Line(Point start, Point end, Point center);
    Line(const Line& other);
    Line(Line&& other) noexcept;
    virtual ~Line();
    Line& operator=(const Line& other);
    Line& operator=(Line&& other) noexcept;
    virtual string ToString() const;
    friend istream& operator>>(istream& input, Line& line);
    friend ostream& operator<<(ostream& output, const Line& line);
};
