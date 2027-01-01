#include "modes/KazuyaUltimate.hpp"

#define ANALOG_STICK_MIN 28
#define ANALOG_STICK_NEUTRAL 128
#define ANALOG_STICK_MAX 228

KazuyaUltimate::KazuyaUltimate() : ControllerMode() {}

void KazuyaUltimate::UpdateDigitalOutputs(const InputState &inputs, OutputState &outputs) {
    outputs.a = inputs.rt1;
    outputs.b = inputs.rf1;
    outputs.x = inputs.rf2;
    // inputs.rf6 (Y position) = Mode (old)
    // inputs.rf5 (R position) = Tilt 3
    outputs.buttonR = inputs.rf3;          // Z / Grab
    outputs.triggerLDigital = inputs.lf4;  // L Shield
    outputs.triggerRDigital = inputs.rf8;  // R Shield moved to MS (top-right pinky)
    outputs.start = inputs.mb1;

    // D-Pad layer via Mod X + Mod Y
    if (inputs.lt1 && inputs.lt2) {
        outputs.dpadUp = inputs.rt4;
        outputs.dpadDown = inputs.rt2;
        outputs.dpadLeft = inputs.rt3;
        outputs.dpadRight = inputs.rt5;
    }

    if (inputs.mb3)
        outputs.dpadLeft = true;
    if (inputs.mb2)
        outputs.dpadRight = true;
}

void KazuyaUltimate::UpdateAnalogOutputs(const InputState &inputs, OutputState &outputs) {
    UpdateDirections(
        inputs.lf3, // Left
        inputs.lf1, // Right
        inputs.lf2, // Down
        inputs.rf4, // Up
        inputs.rt3, // C-Left
        inputs.rt5, // C-Right
        inputs.rt2, // C-Down
        inputs.rt4, // C-Up
        ANALOG_STICK_MIN,
        ANALOG_STICK_NEUTRAL,
        ANALOG_STICK_MAX,
        outputs
    );

    // --- Enj0y Kazuya Smash Box Modifiers ---
    // BTN_RF6 (Y position) = Mode (old): pulls Forward/Back into Down, or uncrouches Down to Neutral
    if (inputs.rf6) {
        if (directions.horizontal) {
            outputs.leftStickX = ANALOG_STICK_NEUTRAL;
            outputs.leftStickY = ANALOG_STICK_MIN;
        } else if (directions.vertical && !directions.up) {
            outputs.leftStickY = ANALOG_STICK_NEUTRAL;
        }
    }

    // BTN_RF5 (R position) = Tilt 3: clean Down-Forward diagonal (~0.72 X, -0.72 Y) for EWGF plink
    if (inputs.rf5) {
        if (directions.horizontal) {
            outputs.leftStickX = ANALOG_STICK_NEUTRAL + (directions.x * 72);
            outputs.leftStickY = ANALOG_STICK_NEUTRAL - 72;
        }
    }

    // Standard B0XX Mod X / Mod Y scaling kept on LT1 / LT2
    if (inputs.lt1) {
        if (directions.horizontal) {
            outputs.leftStickX = ANALOG_STICK_NEUTRAL + (directions.x * 53);
        }
        if (directions.vertical) {
            outputs.leftStickY = ANALOG_STICK_NEUTRAL + (directions.y * 44);
        }
        if (directions.diagonal) {
            outputs.leftStickX = ANALOG_STICK_NEUTRAL + (directions.x * 53);
            outputs.leftStickY = ANALOG_STICK_NEUTRAL + (directions.y * 40);
        }
    }

    if (inputs.lt2) {
        if (directions.horizontal) {
            outputs.leftStickX = ANALOG_STICK_NEUTRAL + (directions.x * 41);
        }
        if (directions.vertical) {
            outputs.leftStickY = ANALOG_STICK_NEUTRAL + (directions.y * 44);
        }
        if (directions.diagonal) {
            outputs.leftStickX = ANALOG_STICK_NEUTRAL + (directions.x * 41);
            outputs.leftStickY = ANALOG_STICK_NEUTRAL + (directions.y * 44);
        }
    }

    if (inputs.lf4) {
        outputs.triggerLAnalog = 140;
    }
    if (inputs.rf8) {
        outputs.triggerRAnalog = 140;
    }

    // Shut off C-stick when using D-Pad layer
    if (inputs.lt1 && inputs.lt2) {
        outputs.rightStickX = ANALOG_STICK_NEUTRAL;
        outputs.rightStickY = ANALOG_STICK_NEUTRAL;
    }
}
