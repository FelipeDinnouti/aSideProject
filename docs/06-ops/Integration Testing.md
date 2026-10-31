# Integration Testing

> GUI automation for AI agents using xdotool.

## Prerequisites

```bash
sudo apt install xdotool bc
```

For screenshots:
```bash
sudo apt install imagemagick
```

## Test Helpers

Source `scripts/test_helpers.sh` for the action library:

| Function | Purpose |
|----------|---------|
| `test_init` / `test_cleanup` | Lifecycle (temp files, traps) |
| `app_start <binary>` | Launch app, find window by PID, focus |
| `app_stop` | Kill app |
| `app_press <key> [delay_ms]` | KeyDown + wait + KeyUp |
| `app_click <x> <y> [hold_ms] [button]` | Mouse click at window-relative coords |
| `app_wait_for_log <pattern>` | Poll app stdout until pattern appears |
| `app_assert_no_crash` | Check app alive + no ASan errors |
| `app_screenshot <file>` | Capture window to PNG |

## Example

```bash
source scripts/test_helpers.sh

test_init
app_start build/game
sleep 2
app_press Escape
app_assert_no_crash && PASS=$((PASS+1))
app_stop
test_report
test_cleanup
```

See `scripts/test_integration.sh` for a working example.
