#pragma once

#include <cstddef>
#include <string>

// Removes comments and string and character literals, keeping line breaks, so
// that a token inside them is not mistaken for code.
inline std::string strip_comments_and_literals(const std::string &source) {
  std::string code;
  code.reserve(source.size());
  enum class State { Code, LineComment, BlockComment, String, Character };
  State state = State::Code;
  for (std::size_t i = 0; i < source.size(); ++i) {
    const char c = source[i];
    const char next = i + 1 < source.size() ? source[i + 1] : '\0';
    switch (state) {
    case State::Code:
      if (c == '/' && next == '/') {
        state = State::LineComment;
        code += "  ";
        ++i;
      } else if (c == '/' && next == '*') {
        state = State::BlockComment;
        code += "  ";
        ++i;
      } else if (c == '"') {
        state = State::String;
        code += ' ';
      } else if (c == '\'') {
        state = State::Character;
        code += ' ';
      } else {
        code += c;
      }
      break;
    case State::LineComment:
      if (c == '\n') {
        state = State::Code;
        code += '\n';
      } else {
        code += ' ';
      }
      break;
    case State::BlockComment:
      if (c == '*' && next == '/') {
        state = State::Code;
        code += "  ";
        ++i;
      } else {
        code += c == '\n' ? '\n' : ' ';
      }
      break;
    case State::String:
    case State::Character: {
      const char close = state == State::String ? '"' : '\'';
      if (c == '\\') {
        code += "  ";
        ++i;
      } else if (c == close || c == '\n') {
        state = State::Code;
        code += c == '\n' ? '\n' : ' ';
      } else {
        code += ' ';
      }
      break;
    }
    }
  }
  return code;
}
