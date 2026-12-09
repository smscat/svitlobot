#pragma once

#include <Arduino.h>

namespace logging {
void error(const String &message);
void warn(const String &message);
void info(const String &message);
void debug(const String &message);
}  // namespace logging
