#include "Common.h"
#include "Button.h"

ButtonTracker::ButtonTracker() {
  reset();
}

void ButtonTracker::reset() {
  lastState = false;
  lastStableState = false;
  longPressReported = false;
  clickPending = false;
  doublePending = false;
  lastDebounceTime = millis();
  pressStartTime = 0;
  clickPendingTime = 0;
  doublePendingTime = 0;
}

ButtonTracker::State ButtonTracker::update(bool currentState, unsigned int debounceInterval) {
  unsigned long now = millis();
  State result = {false, false, false, false, false};

  // Clicks are only confirmed once no further click arrives in time.
  if (clickPending && (now - clickPendingTime) >= DOUBLE_CLICK_INTERVAL) {
    clickPending = false;
    result.wasClicked = true;
  }
  if (doublePending && (now - doublePendingTime) >= DOUBLE_CLICK_INTERVAL) {
    doublePending = false;
    result.wasDoubleClicked = true;
  }

  // Debounce logic
  if (currentState != lastState) {
    lastDebounceTime = now;
    lastState = currentState;
  }

  // Check if debounce period has passed
  if ((now - lastDebounceTime) >= debounceInterval) {
    // Only consider state change if it's different from stable state
    if (currentState != lastStableState) {
      lastStableState = currentState;

      if (currentState) {
        pressStartTime = now;
        longPressReported = false;
      } else if ((now - pressStartTime) < LONG_PRESS_INTERVAL) {
        if (doublePending) {
          doublePending = false;
          result.wasTripleClicked = true;
        } else if (clickPending) {
          clickPending = false;
          doublePending = true;
          doublePendingTime = now;
        } else {
          clickPending = true;
          clickPendingTime = now;
        }
      }
    }
  }

  // Update current pressed state
  result.isPressed = lastStableState;

  // A long press is reported once, while the button is still held
  if (result.isPressed && !longPressReported &&
      (now - pressStartTime) >= LONG_PRESS_INTERVAL) {
    longPressReported = true;
    clickPending = false;
    doublePending = false;
    result.wasClicked = false;
    result.isLongPressed = true;
  }
  return result;
}
