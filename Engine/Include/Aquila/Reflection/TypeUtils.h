#ifndef AQUILA_TYPE_UTILS_H
#define AQUILA_TYPE_UTILS_H

namespace Aquila::Reflection::TypeUtils {

template <typename Fn> struct SetterArg;

template <typename Base, typename V> struct SetterArg<void (Base::*)(V)> : std::true_type {};

template <typename Base> struct SetterArg<void (Base::*)()> : std::false_type {};

template <typename Fn> struct ReturnType;

// Non-const version
template <typename Base, typename R, typename... Args> struct ReturnType<R (Base::*)(Args...)> {
	using type = R;
};

// Const Version
template <typename Base, typename R, typename... Args> struct ReturnType<R (Base::*)(Args...) const> {
	using type = R;
};

template <typename Fn> struct BaseType;

// Non-const version
template <typename Base, typename R, typename... Args> struct BaseType<R (Base::*)(Args...)> {
	using type = Base;
};

// Const Version
template <typename Base, typename R, typename... Args> struct BaseType<R (Base::*)(Args...) const> {
	using type = Base;
};

template <typename Fn> struct ArgumentTypes;

// Non-const version
template <typename Base, typename R, typename... Args> struct ArgumentTypes<R (Base::*)(Args...)> {
	static constexpr size_t count = sizeof...(Args);
	using type = std::tuple<Args...>;
};

// Non-const version
template <typename Base, typename R, typename... Args> struct ArgumentTypes<R (Base::*)(Args...) const> {
	static constexpr size_t count = sizeof...(Args);
	using type = std::tuple<Args...>;
};

template <auto Fn>
concept IsGetter =
	std::is_member_function_pointer_v<decltype(Fn)> && !std::is_void_v<typename ReturnType<decltype(Fn)>::type>;

template <auto Fn>
concept IsSetter = std::is_member_function_pointer_v<decltype(Fn)> && SetterArg<decltype(Fn)>::value &&
	std::is_void_v<typename ReturnType<decltype(Fn)>::type>;
} // namespace Aquila::Reflection::TypeUtils
#endif
