#include "calculator.hpp"
#include "registry.hpp"

#include "di/di.hpp"

#include <print>
#include <string>
#include <utility>

namespace {
  struct foo
  {
    explicit foo(std::string &&name)
      : m_name{std::move(name)}
    {}

    [[nodiscard]] auto message() const -> std::string { return "hello " + m_name; }

    std::string m_name;
  };
}  // namespace

namespace {
  struct foo_scoped
  {
    explicit foo_scoped(std::string &&name)
      : m_name{std::move(name)}
    {}

    [[nodiscard]] auto message() const -> std::string { return "scoped hello " + m_name; }

    std::string m_name;
  };
}  // namespace


auto main() -> int
{
  // create a builder for our DI container
  auto builder = di::builder{};

  // can add registrations here
  builder.add_singleton<foo>("di user");  // note the ctor args can be provided
  builder.add_scoped<foo_scoped>("scoped di user");

  // can pass builder to other TUs to allow for compiler firewalls
  registration::add_calculator(builder);

  // construct the live di root container
  auto di = builder.build();

  // resolve services
  auto const calc = di.get<services::calculator>();
  auto const f = di.get<foo>();

  // ... and use them
  std::println("Calculated: {}", calc->value());
  std::println("{}", f->message());

  {
    auto scope = di.begin_scope();
    auto const f2 = scope.get<foo_scoped>();

    std::println("{}", f2->message());
  }
  return 0;
}
