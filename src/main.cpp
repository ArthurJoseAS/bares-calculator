#include <iomanip>
#include <iostream>
#include "result.h"
#include "parser.h"

#include <vector>
#include "lib/vector.hpp"

void print_vector(vector<string> m_tokens, bool new_line=0){
    std::cout << "[";
  int size=m_tokens.size();
  for(int i=0;i<size;i++){
    std::cout << m_tokens[i];
    if(i!=size-1){
      std::cout << ", ";
    }
  }
  std::cout << "]";
  if(new_line){
    std::cout << "\n";
  }
}
/// @brief Checks whether a given string is an integer. 
bool is_operand(std::string teste){
  try
  {
    std::stoi(teste);
  }
  catch(std::invalid_argument const&){
    return false;
  }
  return true;
}
/// @brief Takes two operation signs and checks if the first operation has precedence over the second one.
/// Exponentiation(^) = 1
/// " * ", " % ", " / " = 2
/// " + ", " - " = 3
/// If the precedence of both operations is the same, it returns false for exponentiation and true for any other. Respecting the operation's association order.
bool higher_precedence(std::string op1, std::string op2){
  int prece1=0;
  int prece2=0;
  if(op1=="+" or op1=="-"){
    prece1 = 3;
  }
  else if(op1 == "*" or op1 == "/" or op1=="%"){
    prece1 = 2;
  } 
  else{
    prece1 = 1;
  }
  if(op2=="+" or op2=="-"){
    prece2 = 3;
  }
  else if(op2 == "*" or op2 == "/" or op2=="%"){
    prece2 = 2;
  } 
  else{
    prece2 = 1;
  }
  if(prece1<prece2){
    return true;
  }
  else if(prece1==prece2){
    if(op1=="^"){
      return false;
    }
    else{
      return true;
    }
  }
  else{ 
    return false;
  }  
}

/// @brief Takes the tokens vector and rearranges it into the postfix format.
/// @param infix_tokens The vector containing the tokens in infix format.
/// @return The vector containing the tokens in postfix format.
vector<string> infixToPost(vector<string> &infix_tokens){
  vector<string> trabalho;
  vector<string> pilha;

  int size = infix_tokens.size();
  for(int i=0;i<size;i++)
  {
      auto this_token = infix_tokens[i];
      if(is_operand(this_token))
      {
        trabalho.push_back(this_token);
      }
      else if(this_token == "(")
      {
        pilha.push_back(this_token);
      }
      else if (this_token == ")") 
      {
        while(not pilha.empty() and pilha.back() != "(")
        {
          trabalho.push_back(pilha.back());
          pilha.pop_back();
        }
        if (!pilha.empty() && pilha.back() == "(")
        {
          pilha.pop_back(); 
        }
      }
      else
      {
        while(not pilha.empty() and pilha.back() != "(" and higher_precedence(pilha.back(), this_token))
        {
          trabalho.push_back(pilha.back());
          pilha.pop_back(); 
        }
        pilha.push_back(this_token);
      }
  }
  while(not pilha.empty())
  {
      trabalho.push_back(pilha.back());
      pilha.pop_back();
  }

  return trabalho;

}
/// Send to the standard output the proper error messages.
void print_error_msg(const Calculator::ResultType& result) {
  switch (result.type) {
  case Calculator::ResultType::NUMERIC_OVERFLOW:
    std::cout << "Numeric overflow error!\n";
    break;
  case Calculator::ResultType::DIVISION_BY_ZERO:
    std::cout << "Division by zero!\n";
    break;
  case Calculator::ResultType::UNDEFINED_VALUE:
    std::cout << "Undefined value!\n";
    break;
  default:
    std::cout << "Unhandled error found!\n";
    break;
  }
}

/// Send to the standard output the proper error messages.
void print_error_msg(const Parser::ResultType& result, const std::string& str) {
  std::string error_indicator(str.size() + 1, ' ');
  // Have we got a parsing error?
  error_indicator[result.at_col] = '^';
  switch (result.type) {
  case Parser::ResultType::PREMATURE_END_OF_INPUT:
    std::cout << "Unexpected end of expression at column (" << result.at_col+1 << ")!\n";
    break;
  case Parser::ResultType::MISSING_TERM:
    std::cout << "Missing <term> at column (" << result.at_col+1 << ")!\n";
    break;
  case Parser::ResultType::EXTRA_SYMBOL:
    std::cout << "Extra symbol after valid expression found at column (" << result.at_col+1
              << ")!\n";
    break;
  case Parser::ResultType::MISSING_CLOSING_PAR:
    std::cout << "Missing closing \")\" at column (" << result.at_col+1
              << ")!\n";
    break;
  case Parser::ResultType::INTEGER_OUT_OF_RANGE:
    std::cout << "Integer constant out of range beginning at column (" << result.at_col+1 
              << ")!\n";
    break;
  // case Parser::ResultType::ILL_FORMED_INTEGER:
  //     std::cout << "Ill formed integer located at column (" << result.at_col+1 << ")!\n";
  //     break;
  default:
    std::cout << "Unhandled error found!\n";
    break;
  }
  // std::cout << "\"" << str << "\"\n";
  // std::cout << " " << error_indicator << '\n';
}

int main() {
  std::string e;
  while(std::getline(std::cin, e) || e == "quit" || e=="q"){
    Parser my_parser;  
    auto result = my_parser.parse(e);
    if (result.type != Parser::ResultType::OK) {
      print_error_msg(result, e);
      my_parser.clear_tokens();
      continue;
    } 
    vector<string> tokens{my_parser.pass_tokens()};
    tokens = infixToPost(tokens);
    my_parser.clear_tokens();
    for( auto& operando : tokens )
    {
      if(operando[0] == '&')
      {
        operando[0] = '-';
      }
    }
    Calculator my_calc(tokens);
    if(my_calc.calculate()){
      my_calc.print_result();
    }
    else{
      print_error_msg(my_calc.getResultType());
    }
  }
  return EXIT_SUCCESS;
}
