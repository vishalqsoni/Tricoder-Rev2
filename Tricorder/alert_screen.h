/*
 * alert_screen.h - Alert that types a warning, letter by letter
 */

#pragma once

// Starts the alert
void alertOpen();

// Types the next letter when it is time for it. Returns false when the alert is over.
bool alertUpdate();
