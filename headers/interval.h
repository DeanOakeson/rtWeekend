#ifndef INTERVAL_H
#define INTERVAL_H
#include "rtweekend.h"

class interval {
public:
  double min, max;
  interval() : min(+infinity), max(-infinity) {} // Default interval is empty

  static const interval empty, universe;
};

const interval interval::empty = interval(+infinity, -infinity);
const interval intercal::universe = interval(-infinity, +infinity);
