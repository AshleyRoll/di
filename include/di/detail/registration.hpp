#pragma once

#include "constructor.hpp"
#include "helpers.hpp"
#include "interfaces.hpp"

#include <memory>
#include <string_view>
#include <tuple>
#include <utility>

namespace di::detail {

  template<di::scope S, typename T, typename... Args>
    requires(S == di::scope::Singleton or S == di::scope::Scoped)
  class persistent_registration final : public registration_interface
  {
  public:
    explicit persistent_registration(Args &&...args)
      : m_ctorArgs{ std::forward<Args>(args)... }
    {}

    auto type_name() -> std::string_view override { return detail::dealiased_full_name<T>(); }
    auto scope() -> di::scope override { return S; }

    // Allow cloning of the scoped registrations only
    auto clone() -> std::unique_ptr<registration_interface> override
    {
      // make a new unique_ptr using our stored args, this will result in a new instance that has no value
      // assigned to the instance ptr yet.
      if constexpr (S == di::scope::Scoped) {
        return std::apply([](Args ...args) -> std::unique_ptr<registration_interface> {
          return std::make_unique<persistent_registration>(std::forward<Args>(args)...);
        }, m_ctorArgs);
      } else {
        // not supported..
        return registration_interface::clone();
      }
    }

    // A stored instance returns a pointer to the shared_ptr
    auto get(container_interface &container) -> std::shared_ptr<void> override
    {
      if (not m_instance) {
        if constexpr (sizeof...(Args) > 0) {
          m_instance = std::move(std::apply(
            [&container]<typename... CtorArgs>(
              CtorArgs &&...args) -> auto { return constructor<T>::make(container, std::forward<CtorArgs>(args)...); },
            m_ctorArgs));
        } else {
          m_instance = constructor<T>::make(container);
        }
      }

      return m_instance;
    }

  private:
    std::tuple<Args...> m_ctorArgs;
    std::shared_ptr<T> m_instance{ nullptr };
  };

  template<typename T, typename... Args>
  class transient_registration final : public registration_interface
  {
  public:
    explicit transient_registration(Args &&...args)
      : m_ctorArgs{ std::forward<Args>(args)... }
    {}

    auto type_name() -> std::string_view override { return detail::dealiased_full_name<T>(); }
    auto scope() -> di::scope override { return di::scope::Transient; }

    // A transient instance returns a pointer to a function to make an instance and taking a container_interface &
    auto get(container_interface &container) -> std::shared_ptr<void> override
    {
      if constexpr (sizeof...(Args) > 0) {
        return std::apply(
          [&container]<typename... CtorArgs>(
            CtorArgs &&...args) -> auto { return constructor<T>::make(container, std::forward<CtorArgs>(args)...); },
          m_ctorArgs);
      } else {
        return constructor<T>::make(container);
      }
    }

  private:
    std::tuple<Args...> m_ctorArgs;
  };


}  // namespace di::detail