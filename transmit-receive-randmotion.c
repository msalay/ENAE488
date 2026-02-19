#include "kilolib.h"

// declare variables
uint8_t new_message = 0;
uint8_t message_sent = 0;
message_t msg;
const uint8_t twobit_mask = 0b00000011;
int cur_motion = 0;

// no setup code required
void setup() {
    // initialize message
    msg.type = NORMAL;
    msg.crc = message_crc(&msg);

}

void set_motion(int new_motion) {
    if (cur_motion != new_motion) {
        if (new_motion == 0) {
        set_motors(0,0);
    } else if (new_motion == 1) {
        spinup_motors();
        set_motors(kilo_straight_left, kilo_straight_right);
    } else if (new_motion == 2) {
        spinup_motors();
        set_motors(0, kilo_turn_right);
    } else{
        spinup_motors();
        set_motors(kilo_turn_left,0);
    }
    cur_motion = new_motion;
    }
}

void loop() {
    // Blink yellow when on message received
    if (new_message) {
        new_message = 0;
        uint8_t twobit_rand = rand_soft()&twobit_mask;
	if (twobit_rand == 0 || twobit_rand == 1) {
            set_color(RGB(1,0,0));
            set_motion(0);
        } else if (twobit_rand == 2) {
            set_color(RGB(0,1,0));
            set_motion(1);
        } else if (twobit_rand == 3) {
            set_color(RGB(0,0,1));
            set_motion(2);
        }
        delay(100);
        set_color(RGB(0,0,0));
    }
}


// turn flag on message reception
void message_rx(message_t *m, distance_measurement_t *d) {
    new_message = 1;
}

message_t *message_tx() {
    return &msg;
}

void message_tx_success() {
    message_sent = 1;
}


int main() {

    // initialize hardware
    kilo_init();

    // register message reception callback
    kilo_message_rx = message_rx;

    // register message_tx function
    kilo_message_tx = message_tx;
    kilo_message_tx_success = message_tx_success;

    // register your program
    kilo_start(setup, loop);

    return 0;
}
