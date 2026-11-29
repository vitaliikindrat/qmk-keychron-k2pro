#pragma once

// Caps Lock = Esc on tap, NAV on hold. Pressing another key while it is down makes it
// NAV at once (no waiting out the tapping term), like the hold-preferred &lt in the ZMK maps.
#define TAPPING_TERM 200
#define HOLD_ON_OTHER_KEY_PRESS
