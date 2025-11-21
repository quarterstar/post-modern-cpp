#include <cassert>     // std::assert
#include <cstdint>     // fixed-width integer types
#include <print>       // std::print, std::println (C++23)
#include <string>      // std::string
#include <type_traits> // std::remove_cvref_t
#include <utility>     // std::declval, std::move

// Some macros for automatically generating the getters/setters described below.
// They may break certain IDE/LSP configurations, so use with caution.
// TODO: Replace them with proper Rust-like procedural macros if they are added
// in a future C++ standard.
#define PP_CONCAT(a, b) a##b
#define DEFINE_ACCESSORS(member)                                               \
  [[nodiscard]] auto PP_CONCAT(get_, member)(this const Self &self) noexcept   \
      -> decltype(auto) {                                                      \
    return self.member;                                                        \
  }                                                                            \
                                                                               \
  auto PP_CONCAT(set_, member)(                                                \
      this Self & self,                                                        \
      std::remove_cvref_t<decltype(std::declval<Self &>().member)>             \
          p_##member) noexcept -> void {                                       \
    self.member = std::move(p_##member);                                       \
  }

// ALWAYS use an aggregate class if it has default state,
// IF there are no invariants or other conditions for the
// members (in case the user constructs with their own data).
class Human {
private:
  // If you rename your class, this reduces the maintenance
  // you have to do, and makes it more clear what you are
  // referring to.
  using Self = Human;

  // ALWAYS use default member initializers for aggregate members.
  // Always keep members as private fields.
  // Aggregate members must ONLY use RAII-compliant types.
  // In this case, age can be anything, so there are no
  // restrictions to our state and therefore it can be default.
  std::string name{};
  uint8_t age{};
  bool has_job{};

  // ALWAYS use getters/setters in case your class needs
  // restricted state in the future.
  // The syntax used should be get_var and set_var.
  // For example:
  // ```cpp
  // [[nodiscard]] auto get_name(this const Self &self) noexcept -> std::string
  // {
  //   return self.name;
  // }
  // [[nodiscard]] auto set_name(this Self &self, std::string p_name) noexcept
  //      -> std::string {
  //   self.name = p_name;
  // }
  // ```
  DEFINE_ACCESSORS(name)
  DEFINE_ACCESSORS(age)
  DEFINE_ACCESSORS(has_job)

public:
  // An aggregate class should NOT have a factory method.
  // Use designated initializers instead.
  // static auto create(/* */) -> Self;

  // ALWAYS use trailing return type syntax (C++11).
  // C++23 feature: deducing this
  auto display(this const Self &self) noexcept -> void {
    // ALWAYS use getters for consistency with code outside the class.
    auto display_name = self.get_name().empty() ? "None" : self.get_name();

    // Prefer std::print/std::println over std::cout (C++23).
    // Always explicitly refer to member variables with `this`/`self`.
    std::println("Name: {} - Age: {} - Has Job: {}", display_name,
                 self.get_age(), self.get_has_job());
  }

  auto pass_year(this Self &self) noexcept -> void {
    // ALWAYS use setters in case you later add a restriction.
    self.set_age(self.get_age() + 1);
  }
};

// Only make a non-aggregate class if it cannot have default state
// or one or more of its members has invariants or other conditions.
class AdultHuman final {
private:
  using Self = AdultHuman;

  // The constructor should not do anything besides initialize
  // the values provided by the factory method.This is because
  // constructors cannot have complex logic like returning
  // errors (other than exceptions) without having a member
  // variable for storing them, which is not idiomatic.
  //
  // Do not use std::move for primitive types; only use for
  // complex types with ownership/heap allocation (e.g. std::string).
  // Moreover, std::move casts its argument to an rvalue, allowing
  // the compiler to consider moving from it instead of copying.
  //
  // If you need to, use std::optional, std::variant, etc for
  // constructors with errors.
  explicit AdultHuman(std::string p_name, uint8_t p_age, bool p_has_job)
      : name(std::move(p_name)), age(p_age), has_job(p_has_job) {
    // ctor should always be empty
  }

  // Class members should ideally only use RAII-compliant types.
  // For consistency, never use default member initializers in a non-aggregate
  // class.
  std::string name;
  uint8_t age;
  bool has_job;

  // Same guidelines as for aggregate classes.
  DEFINE_ACCESSORS(name)
  DEFINE_ACCESSORS(age)
  DEFINE_ACCESSORS(has_job)

public:
  // Always use the [[nodiscard]] attribute to tell the compiler that the
  // return value should not be ignored.
  [[nodiscard]] static auto create(std::string p_name, uint8_t p_age,
                                   bool p_has_job) -> Self {
    // Use assertions for invariants and constraints; only use for
    // "programmer"/debug errors; things that should never
    // happen to the user.
    assert(p_age >= 18);

    // Use std::move both in constructor and in factory.
    return AdultHuman{std::move(p_name), p_age, p_has_job};
  }

  auto display(this const Self &self) noexcept -> void {
    auto display_name = self.get_name().empty() ? "None" : self.get_name();

    std::println("Name: {} - Age: {} - Has Job: {}", display_name,
                 self.get_age(), self.get_has_job());
  }

  // If your class contains RAII-compliant members,
  // you should not define a destructor at all.
  // Otherwise, you may inadvertently disable
  // move operations.
  // ```cpp
  // ~AdultHuman() {
  //   // ...
  // }
  // ```
};

int main() {
  // Prefer direct initialization with braces.
  // It disables narrowing conversions.
  // Direct init over copy-list init so that
  // the compiler does not need to make a temporary
  // (which is usually optimized out anyway).
  auto human{Human{}};
  auto adult_human{AdultHuman::create("John Doe", 18, true)};

  human.display();
  adult_human.display();

  return 0;
}
