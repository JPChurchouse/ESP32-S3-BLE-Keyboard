// =============================================================
//  Phase 1 – USB HID String Injector
//  ESP32-S3 DevKitC-1 (full)
//
//  On USB connect, waits for the host OS to finish enumeration
//  then types PAYLOAD via the HID keyboard interface.
//
//  Edit PAYLOAD and POST_INJECT_KEY to suit your use case.
//  Common follow-up keys: KEY_RETURN, KEY_TAB, or 0 for none.
// =============================================================

#include <Arduino.h>
#include <USB.h>
#include <USBHIDKeyboard.h>

// ── Configuration ────────────────────────────────────────────
static constexpr const char* PAYLOAD         = "Hello from ESP32-S3!";
static constexpr uint8_t     POST_INJECT_KEY = KEY_RETURN;  // sent after string; set 0 to skip
static constexpr uint32_t    ENUM_DELAY_MS   = 2000;        // ms to wait after USB connect
// ─────────────────────────────────────────────────────────────

static USBHIDKeyboard Keyboard;
static bool           injected = false;

// ── Helpers ──────────────────────────────────────────────────

/** Block until USB is connected and the enumeration settle delay has elapsed. */
static void waitForUSBReady()
{
    Serial.println("[HID] Waiting for USB host...");
    while (!USB.begin()) {
        delay(50);
    }
    Serial.printf("[HID] USB connected. Settling for %u ms...\n", ENUM_DELAY_MS);
    delay(ENUM_DELAY_MS);  // give the OS time to finish enumeration + open a window
}

/** Send each character in str then optionally press a follow-up key. */
static void injectString(const char* str, uint8_t postKey)
{
    Keyboard.print(str);

    if (postKey != 0) {
        Keyboard.press(postKey);
        Keyboard.releaseAll();
    }
}

// ── Arduino lifecycle ─────────────────────────────────────────

void setup()
{
    // USB descriptor strings – set before USB.begin()
    USB.manufacturerName("ESP32-S3");
    USB.productName("HID Injector");
    USB.serialNumber("INJECTOR-001");

    // Register the HID device, then start the USB stack
    Keyboard.begin();
    USB.begin();

    // Serial also works over USB when ARDUINO_USB_CDC_ON_BOOT=1
    Serial.begin(115200);
    Serial.println("[HID] USB HID Injector started.");
}

void loop()
{
    if (!injected) {
        waitForUSBReady();

        Serial.printf("[HID] Injecting: \"%s\"\n", PAYLOAD);
        injectString(PAYLOAD, POST_INJECT_KEY);

        injected = true;
        Serial.println("[HID] Injection complete. Idling.");
    }

    // Nothing left to do – sleep the loop task to keep the watchdog happy.
    delay(1000);
}
