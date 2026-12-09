#include "logging.h"

namespace {
void write(const char *level, const String &message) {
    Serial.printf("[%s] [%lu] %s\n", level, static_cast<unsigned long>(millis()),
                  message.c_str());
}
}  // namespace

namespace logging {
void error(const String &message) {
    write("ERROR", message);
}

void warn(const String &message) {
    write("WARN", message);
}

void info(const String &message) {
    write("INFO", message);
}

void debug(const String &message) {
    write("DEBUG", message);
}
}  // namespace logging
