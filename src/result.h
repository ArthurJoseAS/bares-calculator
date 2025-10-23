#ifndef RESULT_H
#define RESULT_H
#include <cstdint>
#include <string>
#include <vector>
#include "lib/vector.hpp"
#include <queue>


using sc::vector;

using std::queue;
using std::string;
/// @brief this class will be used to assess the postfix tokens and handle the result
class Calculator{
    public:
    /// @brief this struct will be used to decide the result of the calculator
    struct ResultType {
    using size_type = std::ptrdiff_t;  

    /// List of possible running errors.
    enum code_t : std::uint8_t {
      OK = 0,
      UNDEFINED_VALUE,
      DIVISION_BY_ZERO,
      NUMERIC_OVERFLOW
    };

    //== Members (public).
    code_t type{ OK };      //!< Error code.

    /// Default contructor.
    /*!
     * @type The error code (enumeration).
     */    ResultType(code_t type = OK) : type{ type } { /* empty */ }
  };

        Calculator(vector<string> constructor)
        {
            m_postfix_tokens=constructor;
        }
        void print_result();
        void set_token(vector<string> token){
            m_postfix_tokens=token;
        }
        bool calculate();
        /// @brief Returns the class' error state.
        ResultType getResultType(){return m_error_state;}
        
    private:
        bool check_out_of_range(int inteiro);

        string solve_arithmetic(string op1, string op2, string symb);
        
        vector<string> m_postfix_tokens;
        
        queue<string> m_postfix_queue;
        
        string m_result;
        
        ResultType::code_t m_error_state;
};
#endif