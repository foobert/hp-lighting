#ifndef CONDITION_H
#define CONDITION_H

#include <vector>
#include <string>

#include "env.h"

enum condition_cmd {
  cnd_state,
  cnd_tick,
  cnd_constant,
  cnd_eq,
  cnd_lt,
  cnd_gt,
  cnd_and,
  cnd_or,
  cnd_nop
};

typedef struct _condition_op {
  condition_cmd c;
  int v;
} condition_op;

// "public"
int eval_ops(std::vector<condition_op> ops, env *e);
std::vector<condition_op> parse_ops(std::string command);

// "private"
void eval_op(condition_op o, std::vector<int> *stack, env *e);
condition_op parse_op(std::string& token);

#endif
