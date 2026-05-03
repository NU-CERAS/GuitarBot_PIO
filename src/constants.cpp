#include "constants.h"
using namespace std;

// Solenoid pin vectors, must be in consecutive order from lowest to highest solenoid

// THESE ARE ARBITRARY VALUES, MUST BE REPLACED WITH ACTUAL PIN NUMBERS 
std::vector<int> string1PinVec = {0,1,2,3,4,5,6,7};
std::vector<int> string2PinVec = {8,9,10,11,12,13,14,15}; // should start at 8
std::vector<int> string3PinVec = {0,1,2,3};
std::vector<int> string4PinVec = {};
std::vector<int> string5PinVec = {0,1,2,3};
std::vector<int> string6PinVec = {};

const std::array<std::vector<int>, 6> stringPinVecs = {
    string1PinVec, 
    string2PinVec, 
    string3PinVec, 
    string4PinVec, 
    string5PinVec, 
    string6PinVec
};

std::array<Adafruit_MCP23X08, 5> testMCPs = {
    Adafruit_MCP23X08(),
    Adafruit_MCP23X08(),
    Adafruit_MCP23X08(),
    Adafruit_MCP23X08(),
    Adafruit_MCP23X08()
};

// MIDI VALUES
const int string1Midi = 40;
const int string2Midi = 45;
const int string3Midi = 50;
const int string4Midi = 55;
const int string5Midi = 59;
const int string6Midi = 64;

const std::array<int, 6> stringMidiValues = {
    string1Midi,
    string2Midi,
    string3Midi,
    string4Midi,
    string5Midi,
    string6Midi
};


// Active solenoid vectors {pin number : active bool}
bool activeString1 = false;
bool activeString2 = false;
bool activeString3 = false;
bool activeString4 = false;
bool activeString5 = false;
bool activeString6 = false;

std::array<bool, 6> activeStringMaps = {
    activeString1,
    activeString2,
    activeString3,
    activeString4,
    activeString5,
    activeString6
};

// Pin assignments {midi : pin number}
std::map<int, int> string1MidiToPin = {{60,12}};//{52,0},{67,3} - from feb 22 //*{55,2} is the correct configuration for the 3rd solenoid on the 1st string (E)
std::map<int, int> string2MidiToPin = {};//{{24,0},{25,1},{26,2},{27,3}}; // should start at 45
std::map<int, int> string3MidiToPin = {};
std::map<int, int> string4MidiToPin = {};
std::map<int, int> string5MidiToPin = {{56,2}};
std::map<int, int> string6MidiToPin = {};

std::array<std::map<int, int>, 6> MidiToPinMaps = {
    string1MidiToPin,
    string2MidiToPin,
    string3MidiToPin,
    string4MidiToPin,
    string5MidiToPin,
    string6MidiToPin
};


// Begin Servo constants

// Servo positions
// These arrays define the high and low positions for each of the servos controlling the guitar strumming mechanism.
// Arbitrary values, must be tuned for actual hardware
int highPos[NUM_SERVOS] = {100, 100};
int lowPos[NUM_SERVOS] = {40, 40};
// Stores the target position each servo should move to based on incoming MIDI velocity
// initialized to 0 for all servos
int servoValues[NUM_SERVOS] = {0, 0};



// 	Tracks whether each servo is currently in an active "hitting" state
bool servoAction[NUM_SERVOS] = {false, false};

// Servo objects for controlling each servo motor
Servo servos[NUM_SERVOS];

// Track current servo positions, false = lowPos, true = highPos
bool currentServoPositions[NUM_SERVOS] = {false, false};
int servoPins[NUM_SERVOS] = {7, 9};