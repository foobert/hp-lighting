#include "plan.h"

std::vector<check> parse_plan(std::string s) {
  std::vector<check> result;
  return result;
}

void eval_check(check c, env *e) {
  int condition_result = eval_ops(c.conditions, e);
  if (condition_result > 0) {
    // execute all actions
    for (const action& a : c.actions) {
      eval_action(a, e);
    }
  }
}
