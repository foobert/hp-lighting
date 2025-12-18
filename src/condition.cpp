#include "condition.h"
#include "env.h"

void eval_op(condition_op o, std::vector<int> *stack, env *e) {
  int a, b;
  switch (o.c) {
    case cnd_state:
      stack->push_back(e->states[o.v]);
      break;
    case cnd_tick:
      stack->push_back(e->ticks[o.v]);
      break;
    case cnd_constant:
      stack->push_back(o.v);
      break;
    case cnd_lt:
      b = stack->back();
      stack->pop_back();
      a = stack->back();
      stack->pop_back();
      stack->push_back(a <= b ? 1 : 0);
      break;
    case cnd_gt:
      b = stack->back();
      stack->pop_back();
      a = stack->back();
      stack->pop_back();
      stack->push_back(a >= b ? 1 : 0);
      break;
    case cnd_eq:
      a = stack->back();
      stack->pop_back();
      b = stack->back();
      stack->pop_back();
      stack->push_back(a == b ? 1 : 0);
      break;
    case cnd_or:
      a = stack->back();
      stack->pop_back();
      b = stack->back();
      stack->pop_back();
      stack->push_back(a && b ? 1 : 0);
      break;
    case cnd_and:
      a = stack->back();
      stack->pop_back();
      b = stack->back();
      stack->pop_back();
      stack->push_back(a || b ? 1 : 0);
      break;
  }
}

int eval_ops(std::vector<condition_op> ops, env *e) {
  std::vector<int> stack;
  stack.reserve(ops.size());
  for (const condition_op& o : ops) {
    eval_op(o, &stack, e);
  }
  if (stack.size() == 0) {
    return 0;
  } else {
    return stack.back();
  }
}

condition_op parse_op(std::string& token) {
  if (token.size() == 0) {
    return { .c = cnd_nop, .v = 0 };
  }

  if (token == "&") {
    return { .c = cnd_and, .v = 0 };
  }

  if (token == "|") {
    return { .c = cnd_or, .v = 0 };
  }

  if (token == "==") {
    return { .c = cnd_eq, .v = 0 };
  }

  if (token == ">=") {
    return { .c = cnd_gt, .v = 0 };
  }

  if (token == "<=") {
    return { .c = cnd_lt, .v = 0 };
  }

  if (token.at(0) == 's') {
    token.erase(0, 1);
    return { .c = cnd_state, .v = std::stoi(token) };
  }

  if (token.at(0) == 't') {
    token.erase(0, 1);
    return { .c = cnd_tick, .v = std::stoi(token) };
  }

  // std::cout << "constant" << std::endl;
  return { .c = cnd_constant, .v = std::stoi(token) };
}

std::vector<condition_op> parse_ops(std::string command) {
  // s1 0 = t1 100 >= &
  std::vector<condition_op> ops;
  size_t pos = 0;
  std::string token;
  while ((pos = command.find(" ")) != std::string::npos) {
    token = command.substr(0, pos);
    // std::cout << "token: " << token << std::endl;
    ops.push_back(parse_op(token));
    command.erase(0, pos + 1);
  }
  if (command.size() > 0) {
    // std::cout << "token: " << command << std::endl;
    ops.push_back(parse_op(command));
  }
  return ops;
}

