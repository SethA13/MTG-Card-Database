#ifndef UTILS_DEBUG_HPP
#define UTILS_DEBUG_HPP

#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <format>
#include <utility>
#include <limits> // For std::numeric_limits (if needed by users of this header, though not directly here)

#ifndef DEBUG_MODE_ON
  #define DEBUG_MODE_ON 1
#endif

static const bool SLG_DEBUG_MODE_IS_ACTIVE = DEBUG_MODE_ON;

#define DEBUG_MSG(color, section, ...)     utils::debugMessageArg(SLG_DEBUG_MODE_IS_ACTIVE, color, section, __VA_ARGS__)

#define INFO_MSG(section, ...)     utils::debugMessageArg(SLG_DEBUG_MODE_IS_ACTIVE, "green", section, __VA_ARGS__)

#define WARN_MSG(section, ...)     utils::debugMessageArg(SLG_DEBUG_MODE_IS_ACTIVE, "yellow", section, __VA_ARGS__)

#define ERROR_MSG(section, ...)     utils::debugMessageArg(SLG_DEBUG_MODE_IS_ACTIVE, "red", section, __VA_ARGS__)

#define DEBUG_MSG_NO_ARGS(color, section, msg_str)     utils::debugMessage(SLG_DEBUG_MODE_IS_ACTIVE, color, section, msg_str)

#define INFO_MSG_NO_ARGS(section, msg_str)     utils::debugMessage(SLG_DEBUG_MODE_IS_ACTIVE, "green", section, msg_str)

#define WARN_MSG_NO_ARGS(section, msg_str)     utils::debugMessage(SLG_DEBUG_MODE_IS_ACTIVE, "yellow", section, msg_str)

#define ERROR_MSG_NO_ARGS(section, msg_str)     utils::debugMessage(SLG_DEBUG_MODE_IS_ACTIVE, "red", section, msg_str)

namespace utils
{

template <typename... Args>
inline void debugMessageArg(bool on,
                            const std::string_view color,
                            const std::string_view engineSection,
                            std::format_string<Args...> formatStr,
                            Args &&...args)
{
  if (!on)
  {
    return;
  }

  std::string msg_prefix = std::string(engineSection);
  if (!msg_prefix.empty())
  {
    msg_prefix += ": ";
  }
  std::string msg_body = std::format(formatStr, std::forward<Args>(args)...);
  std::string full_msg = msg_prefix + msg_body;

  static const std::unordered_map<std::string_view, std::string_view>
    colorCodes = {{"black", "[30m"},
    {"red", "[31m"},
    {"green", "[32m"},
    {"yellow", "[33m"},
    {"blue", "[34m"},
    {"magenta", "[35m"},
    {"cyan", "[36m"},
    {"white", "[37m"},
    {"reset", "[0m"}};

  auto it = colorCodes.find(color);
  std::ostream& out_stream = (color == "red" || color == "yellow") ? std::cerr : std::cout;

  if (it != colorCodes.end())
  {
    out_stream << it->second << full_msg << colorCodes.at("reset") << std::endl;
  }
  else
  {
    out_stream << full_msg << std::endl;
  }
}

inline void debugMessage(bool on,
                         const std::string_view color,
                         const std::string_view engineSection,
                         const std::string& messageStr)
{
  if (!on)
  {
    return;
  }

  std::string msg_prefix = std::string(engineSection);
  if (!msg_prefix.empty())
  {
    msg_prefix += ": ";
  }
  std::string full_msg = msg_prefix + messageStr;

  static const std::unordered_map<std::string_view, std::string_view>
    colorCodes = {{"black", "[30m"},
    {"red", "[31m"},
    {"green", "[32m"},
    {"yellow", "[33m"},
    {"blue", "[34m"},
    {"magenta", "[35m"},
    {"cyan", "[36m"},
    {"white", "[37m"},
    {"reset", "[0m"}};

  auto it = colorCodes.find(color);
  std::ostream& out_stream = (color == "red" || color == "yellow") ? std::cerr : std::cout;

  if (it != colorCodes.end())
  {
    out_stream << it->second << full_msg << colorCodes.at("reset") << std::endl;
  }
  else
  {
    out_stream << full_msg << std::endl;
  }
}

} // namespace utils
#endif // UTILS_DEBUG_HPP
