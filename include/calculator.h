#ifndef CALCULATOR
#define CALCULATOR

#include "../thirdparty/mp2-lab5-list/include/list.hpp"
#include "Container.h"
#include "stack.h"
#include <cmath>
#include <iostream>
#include <map>
#include <string>

enum class TokenType { NUMBER, OPERATION, OPEN_BRACKET, CLOSE_BRACKET, FUNC };

struct Token {
  TokenType type;
  std::string data;
  double val;
  int Prior() const {
    switch (type) {
    case TokenType::OPEN_BRACKET:
    case TokenType::CLOSE_BRACKET:
      return 0;
    case TokenType::FUNC:
      return 4;
    case TokenType::OPERATION:
      if (data == "+" || data == "-")
        return 1;
      if (data == "*" || data == "/")
        return 2;
      return 3;
    default:
      return -1;
    }
  }
};

template <template <typename...> typename ContainerType = Container,
          template <typename...> typename StackType = Stack>
class Calculator {
  std::string infix, postfix;
  ContainerType<Token> infix_cont, postfix_cont;
  StackType<Token> oper;
  StackType<double> nums;
  std::map<std::string, double> var_values;

  void infix_to_cont();
  void ToPostfix();

public:
  Calculator() : infix(""), postfix(""), infix_cont(), postfix_cont() {}

  void SetVar(const std::string &name, double value);
  bool HasVar(const std::string &name) const;
  void ClearVars();

  void SetInfix(std::string expr);
  double CalcPostfix();
  double Calc();
  double eval(std::string expr);
};

#include "../src/calculator.tpp"

#endif
