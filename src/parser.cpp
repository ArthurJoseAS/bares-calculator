#include "parser.h"

#include <cctype>    // std::isspace()
#include <iterator>  // std::distance()
#include <utility>
#include <iostream> //std::cout para debug
/// Sets result attribute with a error code.
/*! This method sets up the current error code.
 *  If an error has previously been set, it has priority and, therefore,
 *  it is kept.
 *
 *  However, if the `force_update` is true, only the error code is replaced
 *  (i.e. the original error column is kept).
 *  This is useful if we need to provide a more accurate/informative
 *  error message for the client.
 *
 *  @param err_code The error code.
 *  @param force_update Flag that requires the error code update.
 */

void Parser::set_err_code(ResultType::code_t err_code, bool force_update) {
  // Update error code only if none is set or a force update is required.
  if (m_result.type == ResultType::OK or force_update) {
    // Store the column where the original error happened only if it's the first error.
    if (m_result.type == ResultType::OK) {
      m_result.at_col = std::distance(m_exp.begin(), m_curr_symb);
    }
    // Update error code.
    m_result.type = err_code;
  }
}
/// @brief checks if the integer constant is out of the short int range
/// @param inteiro a string representing the integer
/// @return true if the integer is out of range false otherwise
bool Parser::check_out_of_range(string inteiro)
{
  if(inteiro[0] == '&')
      {
        inteiro[0] = '-';
      }
  int avaliar=std::stoi(inteiro);
  if(avaliar>32767 or avaliar<-32768){
    return true;
  }
  return false;
} 
/// @brief prints all the tokens in the parser class
/// @param new_line adds a new line to the output stream if true.
void Parser::print_tokens(bool new_line){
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
/// @brief returns the token vector
vector<string> Parser::pass_tokens(){
  return m_tokens;
}
/// @brief clears the token vector
void Parser::clear_tokens(){
  m_tokens.clear();
}
/// @brief Adds the previous character to the token vector
void Parser::add_previous_to_token(){
  std::string temp{*std::prev(m_curr_symb)};
  m_tokens.push_back(temp);
}
/// Dictionary that converts the input character c into its corresponding terminal symbol code.
Parser::term_symb_t Parser::lexer(char c) const {
  switch (c) {
  case '+':
    return term_symb_t::TS_PLUS;
  case '-':
    return term_symb_t::TS_MINUS;
  case '*':
    return term_symb_t::TS_MULT;
  case '/':
    return term_symb_t::TS_DIV;
  case '^':
    return term_symb_t::TS_POT;
  case '%':
    return term_symb_t::TS_MOD;
  case ' ':
    return term_symb_t::TS_WS;
  case 9:
    return term_symb_t::TS_TAB;
  case '0':
    return term_symb_t::TS_ZERO;
  case '(':
    return term_symb_t::TS_OPEN_PAR;
  case ')':
    return term_symb_t::TS_CLOSE_PAR;
  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6':
  case '7':
  case '8':
  case '9':
    return term_symb_t::TS_NON_ZERO_DIGIT;
  case '\0':
    return term_symb_t::TS_EOS;  // end of string: the $ terminal symbol
  }
  return term_symb_t::TS_INVALID;
}

/// Consumes a valid character from the input expression.
void Parser::next_symbol() {
  std::advance(m_curr_symb, 1);  // Same as m_it_curr_symb++;
}

/// Checks whether we reached the end of the input expression string.
bool Parser::end_input() const { return m_curr_symb == m_exp.end(); }

/// Returns the result of trying to match and consume the current character with c.
/*!
 * If the match is not successful, the current character (from the input) **is not consumed**.
 * @param c The current character we want to find & consume from the input source expression.
 * @return true if we got a successful match, false otherwise.
 *
 * @see expect(), next_symbol().
 */
bool Parser::accept(term_symb_t c) {
  // If we have a match, we consume the character from the input source expression.
  if (lexer(*m_curr_symb) == c) {
    next_symbol();
    return true;
  }
  return false;
}

/// Tries to accept() the next valid character.
/*!
 * This method tries to accept the symbol.
 * This may fail if (1) we have a premature end of input; or,
 * (2) we receive from the expression a symbol that does not
 * match the symbol sent as the argument.
 *
 * In the case (1) or (2) we set the error here by calling
 * set_err_code(). The error code is updated only if
 * the error member variable is set to OK (no error).
 *
 * @param c The symbol we are expecting.
 * @return true if the symbol is accepted, false otherwise.
 *
 * @see accept().
 */
bool Parser::expect(term_symb_t c) {
  if (not accept(c)) {
    set_err_code(ResultType::UNEXPECTED_SYMBOL);
  }
  return m_result.type == ResultType::OK;
}

/// Discards any white spaces in the expression until reach a valid character or end of input.
void Parser::skip_ws() {
  // Skip white spaces, while at the same time, check for end of string.
  while (not end_input() and (std::isspace(*m_curr_symb) != 0)) {
    next_symbol();
  }
}

//== Non Terminal Symbols (NTS) functions.

/// Validates and consumes an **expression** from the input expression string.
/*!
 * This method parses a valid expression from the input and, at the same time, it tokenizes its
 * components.
 *
 * Production rule is:
 * ```
 *  <expr> := <term>,{ <wsp>, ("+"|"-"), <wsp>, <term> };
 * ```
 * An expression might be just a single term OR one or more terms with '+'/'-' between them.
 */
bool Parser::expression() {
  // We must receive at least one valid term here.
  skip_ws();
  if (not term()) {
    set_err_code(ResultType::MISSING_TERM);
    return false;
  }
  skip_ws();
  // See if we've got more terms to follow.
  while (accept(term_symb_t::TS_MINUS) or accept(term_symb_t::TS_PLUS) or 
  accept(term_symb_t::TS_DIV) or accept(term_symb_t::TS_POT) or 
  accept(term_symb_t::TS_MULT) or accept(term_symb_t::TS_MOD)) {
    add_previous_to_token();
    skip_ws();
    // We **must** receive a term() for this expression to be valid.
    if (not term()) {
      set_err_code(ResultType::MISSING_TERM);
    } else {
      skip_ws();  // Keep looking for more terms.
    }
  }
  // Return true if everything ran smoothly.
  return m_result.type == ResultType::OK;
}

/// Validates and consumes a **term** from the input expression string.
/*! This method parses and tokenizes a valid term from the input.
 *
 * Production rule is:
 * ```
 *  <term> := <integer>;
 * ```
 * A term is made of a single integer.
 *
 * @return true if a term has been successfuly parsed from the input; false otherwise.
 */
bool Parser::term() {
  // We must receive an integer.
  if(accept(term_symb_t::TS_OPEN_PAR)){
    add_previous_to_token();
    if(not expression()){
      set_err_code(ResultType::EXTRA_SYMBOL);
    }
    if(not accept(term_symb_t::TS_CLOSE_PAR)){
      set_err_code(ResultType::MISSING_CLOSING_PAR);
    }
    add_previous_to_token();
  }
  else if (not integer()) {
    set_err_code(ResultType::MISSING_TERM);
    // If we whish to provide more specific error msg.
    // set_err_code(ResultType::ILL_FORMED_INTEGER);
  }
  return m_result.type == ResultType::OK;
}


/// Validates and consumes an **integer** from the input expression string.
/*! This method parses a valid integer from the input and, at the same time, add the integer to the
 * token list.
 *
 * Production rule is:
 * ```
 * <integer> := 0 | ["-"],<natural_number>;
 * ```
 * A integer might be a zero or a natural number, which, in turn, might begin with an unary minus.
 * @return true if an integer has been successfuly parsed from the input; false otherwise.
 */
bool Parser::integer() {
  // If we got a zero, the integer is done. Go back.
  if (accept(term_symb_t::TS_ZERO)) {
    add_previous_to_token();
    return true;
  }
  // If this is a negative integer, let us consume the unary minus symbol as part of the number.
  if(accept(term_symb_t::TS_MINUS)){
    m_substring+="&";
  }
  // Here is the place where we may replace the `-` with other character to help differentiate the
  // unary minus from the subtraction symbol.

  // Try to valiadate a natural number now.
  return natural_number();
}

/// Validates and consumes a **natural number** from the input string.
/*! This method parses a valid natural number from the input.
 *
 * Production rule is:
 * ```
 * <natural_number> := <digit_excl_zero>,{<digit>};
 * ```
 * @return true if a natural number has been successfuly parsed from the input; false otherwise.
 */
bool Parser::natural_number() {
  // This must be non-zero digit, according to the grammar.
  if (not digit_excl_zero()) {
    return false;  // FAILED HERE.
  }
  m_substring+=*std::prev(m_curr_symb);
  // Consume the remaining digit, if available...
  while (digit()) {
    m_substring+=*std::prev(m_curr_symb);
  }
  m_tokens.push_back(m_substring);
  if(check_out_of_range(m_tokens.back())){
    set_err_code(ResultType::INTEGER_OUT_OF_RANGE);
    m_result.at_col-=m_substring.size();
  }
  m_substring.clear();
  return m_result.type == ResultType::OK;
}

/// Validates  and consumes a **non-zero digit** from the input expression string.
/*! This method parses a single valid non-zero digit from the input.
 *
 * Production rule is:
 * ```
 * <digit_excl_zero> := "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9";
 * ```
 * @return true if a non-zero digit has been successfuly parsed from the input; false otherwise.
 */
bool Parser::digit_excl_zero() { return accept(term_symb_t::TS_NON_ZERO_DIGIT); }

/// Validates and consumes a **digit** from the input expression string.
/*! This method parses a single valid digit from the input.
 *
 * Production rule is:
 * ```
 * <digit> := "0"| <digit_excl_zero>;
 * ```
 * @return true if a digit has been successfuly parsed from the input; false otherwise.
 */
bool Parser::digit() { return (accept(term_symb_t::TS_ZERO) or digit_excl_zero()); }

/*!
 * This is the parser's  **entry point** method that should be called in the client code.
 * This method tries to (recursivelly) validate an expression.
 *
 * @param e The string with the expression to parse.
 * @return The parsing result.
 *
 * @see ResultType
 */
Parser::ResultType Parser::parse(std::string e) {
  m_exp = std::move(e);                     // Update the current input string.
  m_curr_symb = m_exp.begin();              // Defines the first char to be processed (consumed).
  m_result = ResultType{ ResultType::OK };  // Ok, by default,

  // Let us ignore any leading white spaces.
  skip_ws();
  if (end_input()) {
    // Ops, input has finished before we even started to parse...
    set_err_code(ResultType::PREMATURE_END_OF_INPUT);
  } else {
    // Trying to validate an expression.
    if (expression()) {
      // Recall that we only accept one expression per input string.
      // Therefore, at this point there should not be any non-whitespace
      // character in the input string.
      skip_ws();              // Clear any trailing 'whitespaces'.
      if (not end_input()) {  // Is there still any residual symbol left in the string?
        set_err_code(ResultType::EXTRA_SYMBOL);
      }
    }
  }
  return m_result;
}

//==========================[ End of parse.cpp ]==========================//
