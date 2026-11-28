#pragma once

#include <print>

namespace constants {
  struct constant_1
  {
    constant_1()
    {
      std::println("ctor constant_1");
    }
    ~constant_1()
    {
      std::println("dtor constant_1");
    }


    auto value() const -> int { return 100; }
  };
}