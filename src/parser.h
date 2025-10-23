#ifndef PARSER_H
#define PARSER_H

#include <cstdint>
#include <string>

#include <vector>
#include "lib/vector.hpp"

using sc::vector;

using std::string;
/// This class implements a recursive descendant parser.
/*!
 * This class implements a recursive descendant parser (rdp) that validates
 * expressions according to the EBNF grammar below.
 *
 * ```
 *   <expr>            := <term>,{ <wsp>, ("+"|"-"|), <wsp>, <term> };
 *   <term>            := <integer>;
 *   <integer>         := "0" | ["-"],<natural_number>;
 *   <natural_number>  := <digit_excl_zero>,{<digit>};
 *   <digit_excl_zero> := "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9";
 *   <digit>           := "0"| <digit_excl_zero>;
 *   <wsp>             := ? white space chacaracters ?
 * ```
 */
class Parser {
public:
  /// This struct represents the result of the parsing operation.
  struct ResultType {
    //== Alias
    using size_type = std::ptrdiff_t;  //!< Used for column location determination.

    /// List of possible syntax errors.
    enum code_t : std::uint8_t {
      OK = 0,                  //!< Expression successfuly parsed.
      PREMATURE_END_OF_INPUT,  //!< Unexpected end of expression.
      UNEXPECTED_SYMBOL,       //!< Unexpected symbol detected.
      MISSING_TERM,            //!< Missing term in expression.
      EXTRA_SYMBOL,            //!< Unexpected symbol in expression.
      MISSING_CLOSING_PAR,
      INTEGER_OUT_OF_RANGE
      // ILL_FORMED_INTEGER,           //!< Ill formed integer.
    };

    //== Members (public).
    code_t type{ OK };      //!< Error code.
    size_type at_col{ 0 };  //!< Stores the column number where the error happened.

    /// Default contructor.
    /*!
     * @type The error code (enumeration).
     * @col The original column in which the error was detected.
     */
    ResultType(code_t type = OK, size_type col = 0U) : type{ type }, at_col{ col } { /* empty */ }
  };

  //== Public interface
  /// Parses an input source expression.
  /*!
   * This is the method that starts the parsing process.
   * It returns the result of the parsing, with an error message in case something error occurred
   * while parsin the expression. The result object also contains the column in which the error was
   * detected.
   * @exp The expresion we wish to parse.
   * @return The parsing result.
   */
  ResultType parse(std::string exp);
  vector<std::string> pass_tokens();
  //== Special methods
  /// Default constructor
  Parser() = default;
  /// Default destructor
  ~Parser() = default;
  /// Turn off copy constructor. We do not need it.
  Parser(const Parser&) = delete;  // Construtor cópia.
  /// Turn off assignment operator.
  Parser& operator=(const Parser&) = delete;  // Atribuição.
  void print_tokens(bool new_line = false);
  void clear_tokens();
private:
  /// Terminal symbols table.
  enum class term_symb_t : std::uint8_t {  // The symbols:-
    TS_PLUS,                               //!< code for "+"
    TS_MINUS,                              //!< code for "-"
    TS_MULT,
    TS_DIV, 
    TS_MOD,
    TS_POT, 
    TS_OPEN_PAR,
    TS_CLOSE_PAR,  
    TS_ZERO,                               //!< code for "0"
    TS_NON_ZERO_DIGIT,                     //!< code for digits, from "1" to "9"
    TS_WS,                                 //!< code for a white-space
    TS_TAB,                                //!< code for tab
    TS_EOS,                                //!< code for "End Of String"
    TS_INVALID                             //!< invalid token
  };

  //== Private members.
  bool check_out_of_range(string inteiro);
  std::string m_substring="";
  std::string m_exp;                  //!< The source expression to be parsed.
  std::string::iterator m_curr_symb;  //!< Pointer to the current char inside the expression.
  ResultType m_result;  //!< The result for the current expression (either error of OK).
  vector<std::string> m_tokens;
  //std::vector<std::string::iterator> m_open_pars; //the iterators to the open '('
  //== Support parser methods.
  // This function is basicaly a dictionary that associates an input char to a code.
  [[nodiscard]] term_symb_t lexer(char c) const;
  // Advances iterator to the next char in the expression.
  void next_symbol();
  // Tries to accept the requested symbol. No error generated in case of failling to comply.
  bool accept(term_symb_t c);
  // Expecting symbol `c`; if it has not come, then it's an error.
  bool expect(term_symb_t c);
  // Skips any leading WS and stops at the next non-WS character.
  void skip_ws();

  void add_previous_to_token();
  // Checks whether we reached the end of the original expression string.
  [[nodiscard]] bool end_input() const;
  // Sets up the error code and column.
  void set_err_code(ResultType::code_t, bool = false);

  //== Non terminal symbols (NTS) methods.
  bool expression();
  bool term();
  bool integer();
  bool natural_number();
  bool digit_excl_zero();
  bool digit();
};

#endif
