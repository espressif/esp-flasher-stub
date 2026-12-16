/*
 * SPDX-FileCopyrightText: 2025-2026 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 */

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <esp-stub-lib/flash.h>
#include <esp-stub-lib/clock.h>
#include <esp-stub-lib/uart.h>
#include <esp-stub-lib/usb_otg.h>
#include "command_handler.h"
#include "plugin_table.h"
#include "stub_export.h"
#include "transport.h"

#ifdef ESP8266
__asm__(
    ".global esp_main_esp8266\n"
    ".literal_position\n"
    ".align 4\n"
    "esp_main_esp8266:\n"
    "movi a0, 0x400010a8;"
    "j esp_main;");

/* esp_main is only referenced from the assembly entry stub above, which is
 * opaque to LTO; keep it visible so whole-program optimization preserves it. */
void esp_main(void) __attribute__((used, externally_visible));
#endif //ESP8266

/* In .data, because the host patches it. */
STUB_EXPORT_DATA __attribute__((section(".data"))) plugin_start_t plugin_start[PLUGIN_START_SLOTS];

void esp_main(void)
{
    extern uint32_t _bss_start;
    extern uint32_t _bss_end;

    /* Zero BSS section */
    for (uint32_t *p = &_bss_start; p < &_bss_end; p++) {
        *p = 0;
    }

    for (size_t i = 0; i < PLUGIN_START_SLOTS; i++) {
        if (plugin_start[i] != NULL) {
            plugin_start[i]();
        }
    }

    const int transport = stub_transport_detect();

// UART clock boost is limited to chips that bring the core rail up before
// raising the clock. ESP32, ESP32-S2, ESP32-S3, ESP32-S31, ESP32-C2, ESP32-C3,
// and ESP32-C6 set DBIAS in their target clock init; ESP32-P4 has DBIAS solved;
// ESP32-H21 and ESP32-H4 bring up their DC-DC converter.
#if defined(ESP32) || defined(ESP32S2) || defined(ESP32S3) || defined(ESP32P4) || defined(ESP32P4_REV1) ||           \
    defined(ESP32S31) || defined(ESP32H21) || defined(ESP32H4) || defined(ESP32C6) || defined(ESP32C2) ||            \
    defined(ESP32C3)
    uint32_t rom_baudrate = stub_lib_uart_rominit_get_baudrate();
    if (rom_baudrate == 0) {
        // ROM download mode defaults to 115200 baud.
        rom_baudrate = 115200;
    }

    stub_lib_clock_init();

    // The boost changes the UART source clock. Reprogram the divider for the
    // ROM link baud, else UART logging and the OHAI/handshake are corrupted.
    stub_lib_uart_rominit_set_baudrate(UART_NUM_0, rom_baudrate);
#else
    if (transport == TRANSPORT_USB_OTG || transport == TRANSPORT_USB_SERIAL_JTAG || transport == TRANSPORT_PLUGIN) {
        stub_lib_clock_init();
    }
#endif

    stub_lib_flash_init(NULL);
    const struct stub_transport_ops *ops = stub_transport_init(transport);

    // Send OHAI greeting to signal stub is active
    const uint8_t greeting[4] __attribute__((aligned(4))) = {'O', 'H', 'A', 'I'};
    ops->send_frame(&greeting, sizeof(greeting));

    for (;;) {
        size_t frame_length;
        bool frame_error;
        const uint8_t *frame_data = ops->recv_poll(&frame_length, &frame_error);

        if (frame_error) {
            ops->recv_release();
            continue;
        }

        if (frame_data != NULL) {
            handle_command(frame_data, frame_length, ops);
            // Redundant for post-process commands (e.g. READ_FLASH) that release
            // the command frame themselves; recv_release is idempotent and never
            // touches the buffer being received into, so this is safe.
            ops->recv_release();
            continue;
        }

        // Handle chip reset requests via CDC-ACM RTS line toggling in USB-OTG mode
        if (transport == TRANSPORT_USB_OTG && stub_lib_usb_otg_is_reset_requested()) {
            stub_lib_usb_otg_handle_reset();
        }
    }

    // Cleanup
    stub_lib_flash_deinit(NULL);
}
