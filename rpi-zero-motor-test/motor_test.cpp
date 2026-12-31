// motor_test.cpp
// Temporary brushed motor test for Raspberry Pi Zero 2W (Flix-style)
// Uses pigpio for hardware-timed PWM
//
// This folder is for temporary hardware bring-up / testing only.

#include <iostream>
#include <string>
#include <cctype>
#include <unistd.h>
#include <pigpio.h>

using namespace std;

// ---- Configuration (edit these) ----
const int MOTOR_FL = 12;   // Front Left
const int MOTOR_FR = 13;   // Front Right
const int MOTOR_RL = 18;   // Rear Left
const int MOTOR_RR = 19;   // Rear Right

const int PWM_FREQ   = 20000;   // 20 kHz (good for brushed motors)
const int PWM_RANGE  = 1000;    // resolution (0-1000)
const int TEST_DUTY  = 250;     // 25% power (safe start)
const int TEST_TIME  = 2;       // seconds
// ------------------------------------

void setMotor(int pin, int duty) {
    // duty: 0 = off, PWM_RANGE = 100%
    if (duty < 0) duty = 0;
    if (duty > PWM_RANGE) duty = PWM_RANGE;
    gpioPWM(pin, duty);
}

void stopAll() {
    setMotor(MOTOR_FL, 0);
    setMotor(MOTOR_FR, 0);
    setMotor(MOTOR_RL, 0);
    setMotor(MOTOR_RR, 0);
}

void testMotor(const string& name, int pin) {
    cout << "Testing " << name << " at " << (TEST_DUTY * 100 / PWM_RANGE) << "% for "
         << TEST_TIME << "s ..." << endl;

    setMotor(pin, TEST_DUTY);
    sleep(TEST_TIME);
    setMotor(pin, 0);

    cout << "  " << name << " stopped" << endl << endl;
    usleep(500000); // 0.5 s pause
}

int main(int argc, char* argv[]) {
    if (gpioInitialise() < 0) {
        cerr << "pigpio init failed. Is pigpiod running?" << endl;
        cerr << "Run: sudo pigpiod" << endl;
        return 1;
    }

    // Setup pins + frequency
    int pins[] = {MOTOR_FL, MOTOR_FR, MOTOR_RL, MOTOR_RR};
    const char* names[] = {"FL", "FR", "RL", "RR"};

    for (int i = 0; i < 4; i++) {
        gpioSetMode(pins[i], PI_OUTPUT);
        gpioSetPWMfrequency(pins[i], PWM_FREQ);
        gpioSetPWMrange(pins[i], PWM_RANGE);
        gpioPWM(pins[i], 0);               // start off
        cout << names[i] << " -> GPIO " << pins[i] << endl;
    }
    cout << "Ready.\n" << endl;

    // ---- Non-interactive mode ----
    if (argc > 1) {
        string arg = argv[1];
        for (auto& c : arg) c = toupper(c);

        if (arg == "FL")      testMotor("FL", MOTOR_FL);
        else if (arg == "FR") testMotor("FR", MOTOR_FR);
        else if (arg == "RL") testMotor("RL", MOTOR_RL);
        else if (arg == "RR") testMotor("RR", MOTOR_RR);
        else if (arg == "ALL") {
            testMotor("FL", MOTOR_FL);
            testMotor("FR", MOTOR_FR);
            testMotor("RL", MOTOR_RL);
            testMotor("RR", MOTOR_RR);
        } else {
            cerr << "Unknown motor: " << arg << endl;
        }
    }
    // ---- Interactive mode ----
    else {
        cout << "Commands: fl / fr / rl / rr / all / stop / quit" << endl;
        string cmd;
        while (true) {
            cout << "> ";
            if (!(cin >> cmd)) break;

            for (auto& c : cmd) c = tolower(c);

            if (cmd == "quit" || cmd == "exit" || cmd == "q") break;
            else if (cmd == "stop") {
                stopAll();
                cout << "All motors stopped" << endl;
            }
            else if (cmd == "fl")  testMotor("FL", MOTOR_FL);
            else if (cmd == "fr")  testMotor("FR", MOTOR_FR);
            else if (cmd == "rl")  testMotor("RL", MOTOR_RL);
            else if (cmd == "rr")  testMotor("RR", MOTOR_RR);
            else if (cmd == "all") {
                testMotor("FL", MOTOR_FL);
                testMotor("FR", MOTOR_FR);
                testMotor("RL", MOTOR_RL);
                testMotor("RR", MOTOR_RR);
            }
            else {
                cout << "Unknown command" << endl;
            }
        }
    }

    stopAll();
    gpioTerminate();
    cout << "Done - all motors off." << endl;
    return 0;
}
