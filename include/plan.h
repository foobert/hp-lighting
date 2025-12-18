#ifndef PLAN_H
#define PLAN_H

#include <vector>

typedef struct _check {
  std::vector<condition_op> conditions;
  std::vector<action> actions;
} check;

typedef struct _plan {
  uint num_pixels;
  std::vector<check> checks;
} plan;

plan parse_plan(std::string s);
void eval_check(check c, env *e);

#endif
