#pragma once

#include <print>

namespace constants {
  struct constant_2
  {
    constant_2()
    {
      std::println("ctor constant_2");
    }
    ~constant_2()
    {
      std::println("dtor constant_2");
    }

    auto value() const -> int { return 42; }
  };
}