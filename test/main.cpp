#include <unity.h>
#include "condition.h"
#include "action.h"
#include <iostream>

void test_parse_action() {
  std::string command = "9: 1, 2, -1";
  action result = parse_action(command);

  TEST_ASSERT_EQUAL(action_type_hsv, result.type);
  TEST_ASSERT_EQUAL(1, result.value.hsv.delta_h);
  TEST_ASSERT_EQUAL(2, result.value.hsv.delta_s);
  TEST_ASSERT_EQUAL(-1, result.value.hsv.delta_v);
  TEST_ASSERT_EQUAL(9, result.value.hsv.pixel);
}

void test_parse_actions() {
  std::string command = "9: 1, 2, -1; 42 -> 11";
  std::vector<action> result = parse_actions(command);

  action a;

  a = result[0];
  TEST_ASSERT_EQUAL(action_type_hsv, a.type);
  TEST_ASSERT_EQUAL(1, a.value.hsv.delta_h);
  TEST_ASSERT_EQUAL(2, a.value.hsv.delta_s);
  TEST_ASSERT_EQUAL(-1, a.value.hsv.delta_v);
  TEST_ASSERT_EQUAL(9, a.value.hsv.pixel);

  a = result[1];
  TEST_ASSERT_EQUAL(action_type_state, a.type);
  TEST_ASSERT_EQUAL(11, a.value.state.next_state);
  TEST_ASSERT_EQUAL(42, a.value.state.pixel);
}

void test_parse_and_eval_actions() {
  std::string command = "2: 1, 2, -1; 1 -> 11";
  std::vector<action> result = parse_actions(command);

  env e;
  e.ticks[1] = 42;

  eval_action(result[0], &e);
  eval_action(result[1], &e);

  TEST_ASSERT_EQUAL(11, e.states[1]);
  TEST_ASSERT_EQUAL(0, e.ticks[1]);

  TEST_ASSERT_EQUAL(1, e.deltas[2].h);
  TEST_ASSERT_EQUAL(2, e.deltas[2].s);
  TEST_ASSERT_EQUAL(-1, e.deltas[2].v);
}

// --------------------------------

void test_parser_foo() {
  TEST_ASSERT_EQUAL(4, 2+2);
}

void test_eval() {
  env e;
  std::vector<condition_op> ops;
  ops.push_back(condition_op { .c = cnd_constant, .v = 4 });
  ops.push_back(condition_op { .c = cnd_constant, .v = 3 });
  ops.push_back(condition_op { .c = cnd_gt, .v = 0 });
  int result = eval_ops(ops, &e);

  TEST_ASSERT_EQUAL(1, result);
}

void test_parse_and_eval() {
  env e;
  std::string command = "4 3 >=";
  std::vector<condition_op> ops = parse_ops(command);
  int result = eval_ops(ops, &e);

  TEST_ASSERT_EQUAL(1, result);
}

int main(int argc, char **argv) {
  UNITY_BEGIN();
  // condition
  RUN_TEST(test_parser_foo);
  RUN_TEST(test_eval);
  RUN_TEST(test_parse_and_eval);

  // action
  RUN_TEST(test_parse_action);
  RUN_TEST(test_parse_actions);
  RUN_TEST(test_parse_and_eval_actions);
  UNITY_END();
  return 0;
}
