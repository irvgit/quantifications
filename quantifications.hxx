#pragma once

#if __cplusplus < 202302L
#error out of date c++ version, compile with -stdc++=2c
#elif defined(__clang__) && __clang_major__ < 22
#error out of date clang, compile with latest version
#elif !defined(__clang__) && defined(__GNUC__) && __GNUC__ < 14
#error out of date g++, compile with latest version
#elif defined(_MSC_VER) && _MSC_VER < 19
#error out of date msvc, compile with latest version
#elif !defined(__clang__) && !defined(__GNUC__) && !defined(_MSC_VER)
#error compiler unknown, could not detect gcc, clang, or msvc
#else

#include <concepts>
#include <functional>
#include <utility>

namespace irv {
    namespace detail {
        template<
            typename tp_compare_t,
            typename tp_to_t
        >
        concept comparable_by_ranges_equal = requires {
            std::ranges::equal(
                std::declval<tp_compare_t>(),
                std::declval<tp_to_t>()
            );
        };

        struct test_with_fn {
            template<typename tp_with_t>
            requires(requires{
                std::bind_back(
                    std::declval<test_with_fn>(),
                    std::declval<tp_with_t>()
                );
            })
            [[nodiscard]]
            auto constexpr operator()(tp_with_t&& p_with_object)
            const noexcept(noexcept(
                std::bind_back(
                    test_with_fn{},
                    std::declval<tp_with_t>()
                )
            ))
            -> auto {
                return std::bind_back(
                    test_with_fn{},
                    std::forward<tp_with_t>(p_with_object)
                );
            }

            template<
                typename tp_compare_t,
                typename tp_with_t
            >
            requires(
                std::predicate<
                    tp_with_t,
                    tp_compare_t
                >
            )
            [[nodiscard]]
            auto constexpr operator()(
                tp_compare_t&& p_compare_object,
                tp_with_t&&    p_with_object
            )
            const noexcept(
                std::is_nothrow_invocable_v<
                    tp_compare_t,
                    tp_with_t
                >
            )
            -> bool {
                return std::invoke(
                    std::forward<tp_with_t>(p_with_object),
                    std::forward<tp_compare_t>(p_compare_object)
                );
            }

            template<
                typename tp_compare_t,
                typename tp_with_t
            >
            requires(
                !std::predicate<
                    tp_with_t,
                    tp_compare_t
                > &&
                std::equality_comparable_with<
                    tp_compare_t,
                    tp_with_t
                >
            )
            [[nodiscard]]
            auto constexpr operator()(
                tp_compare_t&& p_compare_object,
                tp_with_t&&    p_with_object
            )
            const noexcept(noexcept(std::declval<tp_compare_t>() == std::declval<tp_with_t>()))
            -> bool {
                return std::forward<tp_compare_t>(p_compare_object) == std::forward<tp_with_t>(p_with_object);
            }
            
            template<
                typename tp_compare_t,
                typename tp_with_t
            >
            requires(
                !std::predicate<
                    tp_compare_t,
                    tp_with_t
                > &&
                !std::equality_comparable_with<
                    tp_compare_t,
                    tp_with_t
                > &&
                comparable_by_ranges_equal<
                    tp_compare_t,
                    tp_with_t
                >
            )
            [[nodiscard]]
            auto constexpr operator()(
                tp_compare_t&& p_compare_object,
                tp_with_t&&    p_with_object
            )
            const noexcept(noexcept(
                std::ranges::equal(
                    std::declval<tp_compare_t>(),
                    std::declval<tp_with_t>()
                )
            ))
            -> bool {
                return std::ranges::equal(
                    std::forward<tp_compare_t>(p_compare_object),
                    std::forward<tp_with_t>(p_with_object)
                );
            }
        };
    }
    auto constexpr test_with = detail::test_with_fn{};

    template<
        typename tp_compare_t,
        class... tp_with_ts
    >
    concept testable_with = (... && requires{
        test_with(
            std::declval<tp_compare_t>(),
            std::declval<tp_with_ts>()
        );
    });

    template<
        typename tp_compare_t,
        class... tp_with_ts
    >
    concept nothrow_testable_with = (... && noexcept(
        test_with(
            std::declval<tp_compare_t>(),
            std::declval<tp_with_ts>()
        )
    ));
    
    namespace detail {
        struct all_of_fn {
            template<typename tp_compare_t>
            requires(requires{
                std::bind_front(
                    std::declval<all_of_fn>(),
                    std::declval<tp_compare_t>()
                );
            })
            [[nodiscard]]
            auto constexpr operator()(tp_compare_t&& p_compare_object)
            const noexcept(noexcept(
                std::bind_front(
                    all_of_fn{},
                    std::declval<tp_compare_t>()
                )
            ))
            -> auto {
                return std::bind_front(
                    all_of_fn{},
                    std::forward<tp_compare_t>(p_compare_object)
                );
            }

            template<
                typename tp_compare_t,
                class... tp_with_ts
            >
            requires(
                sizeof...(tp_with_ts) != 0 &&
                testable_with<
                    tp_compare_t,
                    tp_with_ts...
                >
            )
            [[nodiscard]]
            auto constexpr operator()(
                tp_compare_t&&  p_compare_object,
                tp_with_ts&&... p_with_objects
            ) const noexcept(
                nothrow_testable_with<
                    tp_compare_t,
                    tp_with_ts...
                >
            )
            -> bool {
                return (... && test_with(
                    std::forward<tp_compare_t>(p_compare_object),
                    std::forward<tp_with_ts>(p_with_objects)
                ));
            }
        };
    }
    auto constexpr all_of = detail::all_of_fn{};

    namespace detail {
        struct any_of_fn {
            template<typename tp_compare_t>
            requires(requires{
                std::bind_front(
                    std::declval<any_of_fn>(),
                    std::declval<tp_compare_t>()
                );
            })
            [[nodiscard]]
            auto constexpr operator()(tp_compare_t&& p_compare_object)
            const noexcept(noexcept(
                std::bind_front(
                    any_of_fn{},
                    std::declval<tp_compare_t>()
                )
            ))
            -> auto {
                return std::bind_front(
                    any_of_fn{},
                    std::forward<tp_compare_t>(p_compare_object)
                );
            }
            
            template<
                typename tp_compare_t,
                class... tp_with_ts
            >
            requires(
                sizeof...(tp_with_ts) != 0 &&
                testable_with<
                    tp_compare_t,
                    tp_with_ts...
                >
            )
            [[nodiscard]]
            auto constexpr operator()(
                tp_compare_t&&  p_compare_object,
                tp_with_ts&&... p_with_objects
            ) const noexcept(
                nothrow_testable_with<
                    tp_compare_t,
                    tp_with_ts...
                >
            )
            -> bool {
                return (... || test_with(
                    std::forward<tp_compare_t>(p_compare_object),
                    std::forward<tp_with_ts>(p_with_objects)
                ));
            }
        };
    }
    auto constexpr any_of = detail::any_of_fn{};

    namespace detail {
        struct none_of_fn {
            template<typename tp_compare_t>
            requires(requires{
                std::bind_front(
                    std::declval<none_of_fn>(),
                    std::declval<tp_compare_t>()
                );
            })
            [[nodiscard]]
            auto constexpr operator()(tp_compare_t&& p_compare_object)
            const noexcept(noexcept(
                std::bind_front(
                    none_of_fn{},
                    std::declval<tp_compare_t>()
                )
            ))
            -> auto {
                return std::bind_front(
                    none_of_fn{},
                    std::forward<tp_compare_t>(p_compare_object)
                );
            }
            
            template<
                typename tp_compare_t,
                class... tp_with_ts
            >
            requires(
                sizeof...(tp_with_ts) != 0 &&
                testable_with<
                    tp_compare_t,
                    tp_with_ts...
                >
            )
            [[nodiscard]]
            auto constexpr operator()(
                tp_compare_t&&  p_compare_object,
                tp_with_ts&&... p_with_objects
            ) const noexcept(
                nothrow_testable_with<
                    tp_compare_t,
                    tp_with_ts...
                >
            )
            -> bool {
                return !any_of(
                    std::forward<tp_compare_t>(p_compare_object),
                    std::forward<tp_with_ts>(p_with_objects)...
                );
            }
        };
    }
    auto constexpr none_of = detail::none_of_fn{};
}

#endif
