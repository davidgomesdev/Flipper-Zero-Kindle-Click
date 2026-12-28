#pragma once

#include <notification/notification_messages.h>

// Returns true if it dimmed the backlight; then pass `saved` to
// backlight_restore() before exiting.
bool backlight_dim(NotificationApp* notifications, float* saved);
void backlight_restore(NotificationApp* notifications, float saved);
