//
// Created by dan on 2026/1/9.
//

#ifndef THREADTRACELOG_H
#define THREADTRACELOG_H

#include <tuple>
#include <vector>
#include <string>
#include <cstring>
#include <sstream>
#include <utility>
#include <functional>

// #define USE_SPDLOG_AS_PRINTER
//
// integrate magic_enum to print enum's name(instead of value), use log_xx_fmt if need to print enum value
// #define INTEGRATE_MAGIC_ENUM
#ifdef INTEGRATE_MAGIC_ENUM
#include "magic_enum.hpp"
#endif

// pass all or some call arguments
#define log_call(...) \
    ThreadDepthKeeper k1(FILENAME_, __LINE__, __PRETTY_FUNCTION__, true, split_args_str(std::string(#__VA_ARGS__)), make_argvalues(__VA_ARGS__).str_list());

// require format arguments
#define log_call_fmt(...) \
    ThreadDepthKeeper k1(FILENAME_, __LINE__, __PRETTY_FUNCTION__, true, printf_to_string(__VA_ARGS__));

// require const char* argument
#define log_scope(scope_name) ThreadDepthKeeper k2(FILENAME_, __LINE__, scope_name, false)

// require const char* argument and format arguments
#define log_scope_fmt(scope_name, ...) \
    ThreadDepthKeeper k1(FILENAME_, __LINE__, scope_name, true, printf_to_string(__VA_ARGS__));

#define log_info(...)  ThreadTraceLog::log(FILENAME_, __LINE__, InfoLevel, args_to_str(__VA_ARGS__))
#define log_warn(...)  ThreadTraceLog::log(FILENAME_, __LINE__, WarnLevel, args_to_str(__VA_ARGS__))
#define log_error(...) ThreadTraceLog::log(FILENAME_, __LINE__, ErrorLevel, args_to_str(__VA_ARGS__))
#define log_debug(...) ThreadTraceLog::log(FILENAME_, __LINE__, DebugLevel, args_to_str(__VA_ARGS__))

// print single var name + var value
#define log_info_var(...)  ThreadTraceLog::log_variable(FILENAME_, __LINE__, InfoLevel,  std::string(#__VA_ARGS__), __VA_ARGS__)
#define log_warn_var(...)  ThreadTraceLog::log_variable(FILENAME_, __LINE__, WarnLevel,  std::string(#__VA_ARGS__), __VA_ARGS__)
#define log_error_var(...) ThreadTraceLog::log_variable(FILENAME_, __LINE__, ErrorLevel, std::string(#__VA_ARGS__), __VA_ARGS__)
#define log_debug_var(...) ThreadTraceLog::log_variable(FILENAME_, __LINE__, DebugLevel, std::string(#__VA_ARGS__), __VA_ARGS__)

// require format arguments
#define log_info_fmt(...)  ThreadTraceLog::log(FILENAME_, __LINE__, InfoLevel, printf_to_string(__VA_ARGS__))
#define log_warn_fmt(...)  ThreadTraceLog::log(FILENAME_, __LINE__, WarnLevel, printf_to_string(__VA_ARGS__))
#define log_error_fmt(...) ThreadTraceLog::log(FILENAME_, __LINE__, ErrorLevel, printf_to_string(__VA_ARGS__))
#define log_debug_fmt(...) ThreadTraceLog::log(FILENAME_, __LINE__, DebugLevel, printf_to_string(__VA_ARGS__))

// require const char* argument
#define log_set_process_name(...) ThreadTraceLog::set_process_name(__VA_ARGS__)
#define log_set_thread_name(...) ThreadName::getInstance().set(__VA_ARGS__)

#define log_disable_info_print() ThreadTraceLog::disable_info_print();
#define log_disable_warn_print() ThreadTraceLog::disable_warn_print();
#define log_disable_debug_print() ThreadTraceLog::disable_debug_print();
#define log_disable_datetime_print() ThreadTraceLog::disable_datetime_print();

// require std::function<void(const std::string &)> argument
#define log_set_debug_printer(...) LogPrinter::getInstance().set_debug_printer(__VA_ARGS__);
#define log_set_info_printer(...) LogPrinter::getInstance().set_info_printer(__VA_ARGS__);
#define log_set_warn_printer(...) LogPrinter::getInstance().set_warn_printer(__VA_ARGS__);
#define log_set_error_printer(...) LogPrinter::getInstance().set_error_printer(__VA_ARGS__);

#define CHOOSE_TRACE_X(_0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, TRACE_X, ...) TRACE_X

#define TRACE(...) \
    CHOOSE_TRACE_X(, ##__VA_ARGS__, \
              TRACE_10, TRACE_9, TRACE_8, TRACE_7, TRACE_6, TRACE_5, TRACE_4, TRACE_3, TRACE_2, TRACE_1, TRACE_0) \
    (__VA_ARGS__)

#define TRACE_0() \
    () { log_call();

#define TRACE_2(t1, v1) \
    (t1 v1) { log_call(v1);

#define TRACE_4(t1, v1, t2, v2) \
    (t1 v1, t2 v2) { log_call(v1, v2);

#define TRACE_6(t1, v1, t2, v2, t3, v3) \
    (t1 v1, t2 v2, t3 v3) { log_call(v1, v2, v3);

#define TRACE_8(t1, v1, t2, v2, t3, v3, t4, v4) \
    (t1 v1, t2 v2, t3 v3, t4 v4) { log_call(v1, v2, v3, v4);

#define TRACE_10(t1, v1, t2, v2, t3, v3, t4, v4, t5, v5) \
    (t1 v1, t2 v2, t3 v3, t4 v4, t5 v5) { log_call(v1, v2, v3, v4, v5);

#define FILENAME_ (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)

constexpr char InfoLevel = 'I';
constexpr char WarnLevel = 'W';
constexpr char ErrorLevel = 'E';
constexpr char DebugLevel = 'D';

std::string printf_to_string(const char *format, ...);

std::vector<std::string> split_args_str(const std::string &str);

template<typename T>
std::string to_str(const T &value) {
#ifdef INTEGRATE_MAGIC_ENUM
    if constexpr (std::is_enum_v<T>) {
        return std::string(magic_enum::enum_name(value));
    } else {
        std::ostringstream oss;
        oss << value;
        return oss.str();
    }
#else
    std::ostringstream oss;
    oss << value;
    return oss.str();
#endif
}

// overload for std::string to avoid extra streaming overhead
template<>
inline std::string to_str(const std::string &value) {
    return value;
}

// overload for C strings: produce their contents instead of pointer formatting
inline std::string to_str(const char *value) {
    return value ? std::string(value) : std::string("");
}

template<typename T>
std::string args_to_str(const T &t) {
    return to_str(t);
}

template<typename First, typename... Rest>
std::string args_to_str(const First &first, const Rest &... rest) {
    return to_str(first) + ' ' + args_to_str(rest...);
}

class LogPrinter {
public:
    static LogPrinter &getInstance();

    void set_debug_printer(const std::function<void(const std::string &)> &printer);
    void set_info_printer(const std::function<void(const std::string &)> &printer);
    void set_warn_printer(const std::function<void(const std::string &)> &printer);
    void set_error_printer(const std::function<void(const std::string &)> &printer);

    void print(const char level, const std::string &log) const;

private:
    std::function<void(const std::string &)> m_debug_printer;
    std::function<void(const std::string &)> m_info_printer;
    std::function<void(const std::string &)> m_warn_printer;
    std::function<void(const std::string &)> m_error_printer;
};


template<typename... Args>
class ArgValues {
    std::tuple<Args...> arg_values;
    std::vector<std::string> arg_values_strs;

public:
    explicit ArgValues(Args... values) : arg_values(std::forward<Args>(values)...) {
        std::apply([this](const auto &... elems) {
            (arg_values_strs.push_back(to_str(elems)), ...);
        }, arg_values);
    }

    [[nodiscard]] std::vector<std::string> str_list() const {
        return arg_values_strs;
    }
};

template<>
class ArgValues<> {
public:
    [[nodiscard]] std::vector<std::string> str_list() const {
        return {};
    }
};

inline ArgValues<> make_argvalues() {
    return ArgValues<>{};
}

template<typename...Args>
auto make_argvalues(Args&&... args) {
    return ArgValues(std::forward<Args>(args)...);
}

class ThreadTraceLog {
public:
    static void log_scope_enter(const std::string &file,
                                unsigned int line,
                                const std::string &scope_name,
                                bool scope_is_a_function,
                                const std::string &arg = {});

    static void log_scope_exit(const std::string &scope_name,
                               bool scope_is_a_function);

    static void log(const std::string &file,
                    unsigned int line,
                    char level,
                    const std::string &info);

    static void set_process_name(const std::string& name);

    static void disable_info_print();
    static void disable_warn_print();
    static void disable_debug_print();
    static void disable_datetime_print();

    template <typename T>
    static void log_variable(const std::string& file,
                             unsigned int line,
                             char level,
                             const std::string& var_name,
                             const T& var_value) {
        std::ostringstream oss;
        oss << var_name << " = " << to_str(var_value);
        log(file, line, level, oss.str());
    }

private:
    static std::string gen_log(const std::string &file,
                               unsigned int line,
                               char level,
                               const std::string &msg);

    static std::string refine_function_name(const std::string &func_name);

    static std::string gen_head(char level);

    static std::string gen_tail(const std::string &file,
                                unsigned int line);

    static inline bool m_info_print_enabled{true};
    static inline bool m_warn_print_enabled{true};
    static inline bool m_debug_print_enabled{true};
    static inline bool m_datetime_print_enabled{true};

    static inline std::string m_process_name;
};


class ThreadDepthKeeper {
public:
    ThreadDepthKeeper(const std::string &file,
                      unsigned int line,
                      const std::string &scope_name,
                      bool scope_is_a_function,
                      const std::vector<std::string> &arg_names = {},
                      const std::vector<std::string> &arg_values = {});

    ThreadDepthKeeper(const std::string &file,
                      unsigned int line,
                      const std::string &scope_name,
                      bool scope_is_a_function,
                      const std::string &arg);

    ~ThreadDepthKeeper();

private:
    std::string m_scope_name;
    bool m_scope_is_a_function{false};
    bool m_active{false};
};

class ThreadName {
public:
    static ThreadName &getInstance();

    const std::string &get();

    void set(const std::string &name);

private:
    std::string m_name;
};

#endif //THREADTRACELOG_H
