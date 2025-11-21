# Post-Modern C++ (pmcpp)

This is a guideline, infrastructure setup, and specification for C++ projects that provides a modern, secure, and strict template for the language and build configuration to enhance your development experience. We emphasize compile-time over runtime checking, troubleshooting errors instead of bugs, invariants, clean code, use of modern C++ features, and modern programming paradigms. Everything listed here is under active research and subject to change as new standards for the language arrive.

The guidelines can be used for any C++ project, part or whole, whereas the infrastructure setup is a curated set of tools that work together very nicely and we strongly recommend using.

The guidelines are **not** a tutorial for C++, and they should merely be treated as a reference. All of the recommended C++ practices are not a tutorial for modern C++ either and preliminary familiarity is highly advised.

## Table of Contents

- [Guidelines](#the-guidelines)
- [Infrastructure](#infrastructure)

## Guidelines

This is the main part of the project. The project ostensively presents the guidelines using code snippets and comprehensive expositions. Each guideline component is about a concrete language construct or a set of related constructs. More information about the components available may be found in the [guidelines](./guidelines) directory.

## Infrastructure

### Tech Stack

- Dependency Manager: Nix Flakes
- Programming Language: C++
- Build System: Meson
- Formatter: clang-format, clang-tidy

### Formatting

For formatting and style enforcement:

```
git ls-files '*.cpp' '*.cc' '*.cxx' '*.c' '*.hpp' '*.h' '*.hh' '*.hxx' | xargs -r clang-format -i
```

For semantic static analysis:

```
git ls-files '*.cpp' '*.cc' '*.cxx' '*.c' '*.hpp' '*.h' '*.hh' '*.hxx' | xargs -r clang-tidy -p build -fix -fix-errors --extra-arg=-Wno-unknown-warning-option --extra-arg=-Qunused-arguments
```

## Resources

I have provided some resources here for learning modern and safe C++, as well as references to material that is considered more obscure but still important.

### Papers

- [P1729R5 - Text Parsing](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2024/p1729r5.html)
- [P0542R14 - Modules in C++20](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2020/p0542r14.html)
- [P0898R4 - Coroutines](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2019/p0898r4.pdf)
- [P0960R7 - Ranges](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2019/p0960r7.html)
- [P0385R6 - constexpr for std::string](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2020/p0385r6.html)

### Websites

- [refactoring.guru](https://refactoring.guru)
- [C++ Stories](https://www.cppstories.com)
- [Meeting C++](https://meetingcpp.com)

### Books and Reference Material

- C++ Primer (5th Edition) by Lippman, Lajoie, and Moo: a good tutorial and reference book for C++
- [Programming Notes for Professionals books - C++](https://goalkicker.com/CPlusPlusBook/)

### Blogs & Articles

- [Fluent C++](https://www.fluentcpp.com/): tips for clean and modern C++ code
- [The Cherno C++ Blog](https://thecherno.medium.com/): modern C++ tutorials and insights
- [Michał Górny's C++ Blog](https://akrzemi1.wordpress.com/): deep dives into C++ internals

### Podcasts

- [CppCast](https://cppcast.com/): interviews with C++ experts and community news
- [The C++ Weekly Podcast](https://www.youtube.com/c/CppWeekly): modern C++ techniques and patterns

### Newsletters

- [Modernes C++](https://www.modernescpp.com/): weekly modern C++ news and tips
- [C++ Insights Newsletter](https://cppinsights.io/): explores the hidden transformations in C++ code

### GitHub Repos & Libraries

- [abseil-cpp](https://github.com/abseil/abseil-cpp): Google's collection of C++ libraries
- [fmtlib/fmt](https://github.com/fmtlib/fmt): modern formatting library (`std::format` inspired)
- [GSL (Guideline Support Library)](https://github.com/microsoft/GSL): safer C++ patterns

### Tools & Utilities

- [Clang-Tidy](https://clang.llvm.org/extra/clang-tidy/): static analysis and modern C++ linting
- [Cppcheck](http://cppcheck.sourceforge.net/): static analysis for bug detection
- [Sanitizers (ASAN, UBSAN, LSAN, MSAN)](https://clang.llvm.org/docs/AddressSanitizer.html): runtime detection of memory and undefined behavior issues
- [Compiler Explorer](https://godbolt.org/): inspect compiler output for C++ code
- [Meson Build System](https://mesonbuild.com/): fast and modern C++ build system
- [Conan Package Manager](https://conan.io/): modern dependency management for C++ projects

## Credits

A lot of code and inspiration has been taken from these projects and snippets:

- https://github.com/franneck94/CppProjectTemplate
- https://gist.github.com/mortie/62dabf3baf0305a92c1ca7cf8fe76777

## License

All code and guidelines are licensed under the [MIT License](LICENSE).
