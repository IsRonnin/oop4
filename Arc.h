#pragma once

#include "Line.h"

using namespace std;

class Arc : public Line {
    double* radius_;
    bool* clockwise_;

    double radius() const;
    bool clockwise() const;

public:
    Arc();
    Arc(Point start, Point end, Point center, double radius, bool clockwise);
    Arc(const Arc& other);
    Arc(Arc&& other) noexcept;
    ~Arc() override;

    Arc& operator=(const Arc& other);
    Arc& operator=(Arc&& other) noexcept;

    string ToString() const override;

    friend istream& operator>>(istream& input, Arc& arc);
    friend ostream& operator<<(ostream& output, const Arc& arc);
};
