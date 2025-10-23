#include "result.h"
#include <cmath>
#include <iostream>
/// @brief Prints the result.
void Calculator::print_result(){
    std::cout << m_result << "\n";
}
/// @brief checks if the integer constant is out of the short int range
/// @param inteiro the integer 
/// @return true if the integer is out of range false otherwise
bool Calculator::check_out_of_range(int inteiro){
  if(inteiro>32767 or inteiro<-32768)
  {
    return true;
  }
  return false;
}
/// @brief Solves a specified binary operation, op2 # op1, where # is an operation and the op's are integers.
/// @param op1 A string representing an integer to the right of the operation. 
/// @param op2 A string representing an integer to the left of the operation.
/// @param symb A string representing the operation sign.
/// @return A string with the result or ERROR in case there's an error, also changing the calculator's m_error_state.
string Calculator::solve_arithmetic(string op1, string op2, string symb){
    int resultado;
    int opr1 = std::stoi(op1);
    int opr2 = std::stoi(op2);
    if(symb == "+"){
        resultado = opr2 + opr1;
        if(check_out_of_range(resultado)){
            m_error_state=ResultType::code_t::NUMERIC_OVERFLOW;
            return "ERROR";
        }
    }
    else if(symb == "-"){
        resultado = opr2-opr1;
        if(check_out_of_range(resultado)){
            m_error_state=ResultType::code_t::NUMERIC_OVERFLOW;
            return "ERROR";
        }
    }
    else if(symb == "*"){
        resultado = opr2*opr1;
        if(check_out_of_range(resultado)){
            m_error_state=ResultType::code_t::NUMERIC_OVERFLOW;
            return "ERROR";
        }
    }
    else if(symb == "/"){
        if(opr1==0){
            m_error_state=ResultType::code_t::DIVISION_BY_ZERO;
            return "ERROR";
        }
        resultado = opr2/opr1;
    }
    else if(symb == "^"){
        if(opr1 == 0 and opr2 == 0)
        {
            m_error_state=ResultType::code_t::UNDEFINED_VALUE;
            return "ERROR";
        }
        resultado=std::pow(opr2, opr1);
        if(check_out_of_range(resultado)){
            m_error_state=ResultType::code_t::NUMERIC_OVERFLOW;
            return "ERROR";
        }
    }
    else if(symb == "%"){
        if(opr1==0){
            m_error_state=ResultType::code_t::DIVISION_BY_ZERO;
            return "ERROR";
        }
        resultado = opr2%opr1;
    }
    return std::to_string(resultado);
}
bool is_operand(string test); //forward declaration of the function is_operand

/// @brief Finds the result of the postfixed expression.
/// @return A boolean that is true if the calculation found a valid result and false if it runs into an error.
bool Calculator::calculate(){
    for(auto a: m_postfix_tokens)
    {
        m_postfix_queue.push(a);
    }
    string symb;
    vector<string> pilha_inteiros;
    string operand1, operand2;
    while(not m_postfix_queue.empty()){
        symb=m_postfix_queue.front();
        m_postfix_queue.pop();
        if(is_operand(symb)){
            pilha_inteiros.push_back(symb);
        }
        else{
            operand1=pilha_inteiros.back();
            pilha_inteiros.pop_back();
            operand2 = pilha_inteiros.back();
            pilha_inteiros.pop_back();
            string resultado;
            resultado = solve_arithmetic(operand1, operand2, symb);
            if(resultado=="ERROR"){
                return false;
            }
            pilha_inteiros.push_back(resultado);
        }
    }
    m_result = pilha_inteiros.back();
    return true;
}