# Minimal Scratch Project (ESP32-C3 MD50E 1.3" Round)

Fresh, self-contained folder to light the display with LVGL—no shared files outside this directory.

## Layout (all local)
- platformio.ini — custom board `BOARD_VIEWE_ESP32_C3_MD50E`, Arduino 3.1.1; pulls lvgl via `lib_deps`, uses vendored ESP32_Display_Panel in `lib/`
- boards/BOARD_VIEWE_ESP32_C3_MD50E.json — board definition
- src/main.cpp — minimal label demo
- src/lvgl_port_v8.cpp|h — LVGL glue task + mutex
- src/ESP_Panel_Board_Custom.h / ESP_Panel_Board_Supported.h / ESP_Panel_Conf.h — board/panel config used by ESP_Panel
- lv_conf.h — LVGL config (local)

## Build and Flash
```bash
platformio run --project-dir . --target upload
platformio device monitor --project-dir . --baud 115200
```

## Notes
- `LV_CONF_PATH` points to the local `lv_conf.h` here.
- ESP32_Display_Panel is vendored in `lib/`; lvgl is pulled via `lib_deps`.
- Mutex wrappers `lvgl_port_lock/unlock` are required for safe UI creation.

## Expected
- Backlight on, "Hello MD50E" centered on screen, serial prints from setup.
