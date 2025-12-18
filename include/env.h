#ifndef ENV_H
#define ENV_H

#include <vector>

typedef struct _delta_hsv {
  int h;
  int s;
  int v;
} delta_hsv;

typedef struct _env {
  std::vector<int> states;
  std::vector<int> ticks;
  std::vector<delta_hsv> deltas;
} env;

#endif
