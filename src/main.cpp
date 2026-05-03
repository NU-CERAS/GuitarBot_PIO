#include <Arduino.h>
#include <Adafruit_MCP23X08.h>
#include "midihandler.h"
#include "constants.h"
#include "servo-control.h"
#include <iostream>
// put function declarations here:

void initializeActiveSolenoidMap(std::vector<int> pinVec, bool &activeString, Adafruit_MCP23X08 &mcp);
void initializeMidiToPinMap(std::vector<int> pinVec, std::map<int, int> &midiToPinMap, int baseMidiValue);

// Assume we have 6 MCP23017 for 6 strings
// Adjust as needed
const int numMCPs = 6;

Adafruit_MCP23X08 stringMCPs[numMCPs];

uint8_t mcpAddresses[numMCPs] = {0x20, 0x24}; // tbd

Adafruit_MCP23X08 test;//* test
Adafruit_MCP23X08 test2;//* test


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial.println("setup ran"); 

  // Initialize each multiplexer
  // Update addresses for actual board configuration
  // for (int i = 0; i < numMCPs; i++) {
  //     stringMCPs[i].begin_I2C(mcpAddresses[i]);
  // }
  /*
  testMCPs[0].begin_I2C(0x20);
  testMCPs[1].begin_I2C(0xFF); // *dummy multiplexer
  testMCPs[2].begin_I2C(0xFF); // *dummy multiplexer
  testMCPs[3].begin_I2C(0xFF); // *dummy multiplexer
  testMCPs[4].begin_I2C(0x24);
  /*
  // Initialize active solenoid maps
  for (size_t i = 0; i < stringPinVecs.size(); i++) {
      initializeActiveSolenoidMap(stringPinVecs[i], activeStringMaps[i], stringMCPs[i]);
  }

  // Initialize midi to pin assignment maps
  for (size_t i = 0; i < MidiToPinMaps.size(); i++) {
      initializeMidiToPinMap(stringPinVecs[i], MidiToPinMaps[i], stringMidiValues[i]);
  }
  */
    // Initialize active solenoid maps
  
  //initializeActiveSolenoidMap(stringPinVecs[0], activeStringMaps[0], testMCPs[0]);
  //initializeActiveSolenoidMap(stringPinVecs[4], activeStringMaps[4], testMCPs[4]);
  pinMode(12, OUTPUT);
  digitalWrite(12, LOW);
  /*
  for (int i = 0; i < 16; i++){
    testMCPs[0].digitalWrite(i, LOW);
    testMCPs[4].digitalWrite(i, LOW);
  }

  initializeServos(); //* initialize

  Serial.println("initialized mcps, solenoid maps, midi to pin assignment maps"); 
  */
}

void loop() {
  // test.digitalWrite(0, HIGH);
  // delay(500);
  // Serial.print("ON");
  // test.digitalWrite(0, LOW);
  // delay(500);
  // Serial.print("OFF");
  
  readAndProcessMIDI();

  //updateServoHits();//* servo
  
//   Serial.println("Low E Size:" + String(string1MidiToPin.size()));
//   Serial.println("A Size:" + String(string2MidiToPin.size()));
//   Serial.println("D Size:" + String(string3MidiToPin.size()));
//   Serial.println("G Size:" + String(string4MidiToPin.size()));
//   Serial.println("B Size:" + String(string5MidiToPin.size()));
//   Serial.println("High E Size:" + String(string6MidiToPin.size()));
  
}

// function definitions

// initializes the active solenoid map for a string
void initializeActiveSolenoidMap(std::vector<int> pinVec, bool &activeString, Adafruit_MCP23X08 &mcp) {
    activeString = false;
    for (int pin : pinVec) {
        mcp.pinMode(pin, OUTPUT);
    }
}

// initializes the midi to pin assignment map for a string
void initializeMidiToPinMap(std::vector<int> pinVec, std::map<int, int> &midiToPinMap, int baseMidiValue) {
  for (size_t i = 0; i < (pinVec.size() + 1); i++) {
    if (i == 0) {
        midiToPinMap[baseMidiValue] = -1;
    }
    else {
        midiToPinMap[baseMidiValue + i] = pinVec[i-1];
    }
  }
}

