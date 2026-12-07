#include "ParenthesesMatch.h"
#include <cstring>

bool parenthesesMatch(const char* str){
   Stack<char> stack;
   for (int i = 0; i < strlen(str); i++) {
      if (str[i] == '(') {
         stack.push('(');
      }
      else if (str[i] == ')') {
         if (stack.empty()) {
            return false;
         }
         stack.pop();
      }
   }
   return stack.empty();
}
