/**
 * @file display_hw_checks_MINI.cpp
 */
#include "display_hw_checks.hpp"

void lcd::bare_communication_check() {
    // FYSETC panels can return invalid status over the original readback path.
    // Skip periodic readback and resets to avoid white flashes.
}

void lcd::communication_check() {
    bare_communication_check();
}
