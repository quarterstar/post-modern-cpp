// Use an anonymous namespace for constants that
// should not be accessible in other TUs (i.e. C++ files).
namespace {
// If the type is not constexpr-compatible, use const instead.
constexpr f32 TAX_RATE = 0.02;
} // namespace

// Equivalently to the above,
// the static changes linkage from external to internal.
// Anonymous namespaces should ALWAYS be preferred over this when
// possible because static is historically linked to the preprocessor model.
static constexpr f32 TAX_RATE = 0.02;

// Use inline constexpr for constants that
// should be accessible from all translation units.
// constexpr variables are not inline by default,
// whereas constexpr functions are.
// The inline ensures that it can be defined
// in headers without violating ODR.
inline constexpr f32 PI = 3.14;

class Car {
  // Use inline static constexpr (C++17) for declaring a private
  // constant in a class. This will be shared across all instances
  // of the class.
  //
  // The compiler interprets static differently when
  // used in the context of a class than in global scope. Here, it means
  // that it belongs to the class itself.
  inline static constexpr f32 MAX_SPEED = 200.0;
}
