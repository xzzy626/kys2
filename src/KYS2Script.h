#pragma once
#include "FunctionTrait.h"
#ifdef _WIN32
#include "lua.hpp"
#else
#include "lua5.3/lua.hpp"
#endif
#include <string>
#include <array>
#include <type_traits>

class KYS2Script
{
public:
    KYS2Script();
    ~KYS2Script();

    lua_State* lua_state_ = nullptr;

    static KYS2Script* getInstance()
    {
        static KYS2Script s;
        return &s;
    }

    int runKYS2Script(const std::string& filename);

    int registerKYS2EventFunctions();

    template <typename F, typename C, std::size_t... I, std::size_t N>
    static auto runner_impl(F f, C* c, const std::array<int, N>& e, std::index_sequence<I...>)
    {
        return (c->*f)(e[I]...);
    }

    template <typename F, typename C, std::size_t N>
    static typename std::enable_if<check_return_type<F, C, void>::value, int>::type
        runner(F f, C* c, const std::array<int, N>& e, lua_State* L)
    {
        runner_impl(f, c, e, std::make_index_sequence<arg_counter<F, C>::value> {});
        return 0;
    }

    template <typename F, typename C, std::size_t N>
    static typename std::enable_if<check_return_type<F, C, bool>::value, int>::type
        runner(F f, C* c, const std::array<int, N>& e, lua_State* L)
    {
        lua_pushboolean(L, runner_impl(f, c, e, std::make_index_sequence<arg_counter<F, C>::value> {}));
        return 1;
    }
};

