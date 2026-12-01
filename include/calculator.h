#ifndef CALCULATOR
#define CALCULATOR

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
      if (data == "+" || data == "-") {
        return 1;
      } else if (data == "*" || data == "/") {
        return 2;
      }
      return 3;
    default:
      return -1;
    }
  }
};

class Calculator {
  std::string infix, postfix;
  Container<Token> infix_cont, postfix_cont;
  Stack<Token> oper;
  Stack<double> nums;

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

#endif
