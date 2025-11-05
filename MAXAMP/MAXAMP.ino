#include "BluetoothA2DPSink.h"

BluetoothA2DPSink a2dp_sink;

void setup() {
    i2s_pin_config_t my_pin_config = {
        .bck_io_num = 22,  // BCLK of MAX98357A
        .ws_io_num = 21,  // LRC of MAX98357A
        .data_out_num = 23, // DIN of MAX98357A
        .data_in_num = I2S_PIN_NO_CHANGE
    };
    a2dp_sink.set_pin_config(my_pin_config);
    a2dp_sink.start("BH_Music");
}

void loop() {
}
