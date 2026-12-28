// Dims the Flipper's backlight while the app runs.
//
// The firmware turns the backlight on at the saved brightness on every key
// press, so a dim level only holds if that setting changes. Apps have no API for
// it: this mirrors the start of NotificationApp (firmware 1.5.1) and changes the
// value in RAM only. The saved setting is never written.

#include "backlight.h"

#include <furi_hal.h>

#define DIM_BRIGHTNESS   0.01f
#define SETTINGS_VERSION 0x02

typedef struct {
    uint8_t value_last[2];
    uint8_t value[2];
    uint8_t index;
    Light light;
} LedLayer;

typedef struct {
    FuriMessageQueue* queue;
    FuriPubSub* event_record;
    FuriTimer* display_timer;
    LedLayer display;
    LedLayer led[3];
    uint8_t display_led_lock;
    struct {
        uint8_t version;
        float display_brightness;
    } settings;
} NotificationAppHead;

bool backlight_dim(NotificationApp* notifications, float* saved) {
    NotificationAppHead* app = (NotificationAppHead*)notifications;
    // Another layout: leave it alone.
    if(app->settings.version != SETTINGS_VERSION) return false;
    *saved = app->settings.display_brightness;
    // Already darker (off): leave it.
    if(*saved <= DIM_BRIGHTNESS) return false;
    app->settings.display_brightness = DIM_BRIGHTNESS;
    notification_message(notifications, &sequence_display_backlight_on);
    return true;
}

void backlight_restore(NotificationApp* notifications, float saved) {
    NotificationAppHead* app = (NotificationAppHead*)notifications;
    app->settings.display_brightness = saved;
    notification_message(notifications, &sequence_display_backlight_on);
}
